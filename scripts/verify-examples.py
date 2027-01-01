#!/usr/bin/env python3
"""Verify released CRT SDK examples on native hosts and in Linux/x64 packages."""

import argparse
from dataclasses import dataclass
import hashlib
import json
import os
from pathlib import Path
import platform
import shlex
import shutil
import signal
import subprocess
import sys
import tarfile
import tempfile
import time
from urllib.parse import quote


@dataclass(frozen=True)
class Project:
    path: str
    marker: str
    smoke: bool = True
    web: bool = False

    @property
    def name(self):
        return Path(self.path).name

    @property
    def arguments(self):
        return ['--smoke'] if self.smoke else []


EXAMPLES = (
    Project('examples/01-hello-c', 'Hello from CRT C!', smoke=False),
    Project('examples/02-hello-cpp', 'Hello from CRT C++!', smoke=False),
    Project('examples/03-filesystem', 'filesystem: bytes, directory listing and cleanup verified', smoke=False),
    Project('examples/04-threading', 'threading: four workers joined, sum=10000', smoke=False),
    Project('examples/05-network', 'network: loopback HTTP 200, body and timeout verified', smoke=False),
    Project('examples/06-graphics', 'graphics: raster scene verified'),
    Project('examples/07-media', 'media: 48 fixture frames decoded to EOF'),
    Project('examples/08-ui', 'ui: pointer, keyboard and repaint verified'),
    Project('examples/09-web', 'web: local page loaded, title and background pixel verified', web=True),
)
SHOWCASE = (Project('showcase/crt-showcase', 'showcase: graphics, MediaView and WebView composed, source=file', web=True),)
SUITES = {'examples': EXAMPLES, 'showcase': SHOWCASE, 'all': EXAMPLES + SHOWCASE}
WORKERS = {'crtweb_host', 'WebProcess', 'NetworkProcess'}
HOSTS = {
    ('Linux', 'x86_64'): 'linux-x64',
    ('Linux', 'aarch64'): 'linux-arm64',
    ('Darwin', 'aarch64'): 'macos-arm64',
    ('Windows', 'x86_64'): 'win-x64',
    ('Windows', 'aarch64'): 'win-arm64',
}
ARCHITECTURES = {'amd64': 'x86_64', 'arm64': 'aarch64'}
SCRIPTS = Path(__file__).resolve().parent


class VerificationError(Exception):
    pass


def require(condition, message):
    if not condition:
        raise VerificationError(message)


def digest(path):
    with path.open('rb') as file:
        return hashlib.file_digest(file, 'sha256').hexdigest()


def write_json(path, value):
    path.write_text(json.dumps(value, indent=2) + '\n', encoding='utf-8')


def command(*args, timeout=240):
    argv = list(map(str, args))
    result = subprocess.run(argv, capture_output=True, text=True, timeout=timeout)
    if result.returncode:
        raise VerificationError(f'{shlex.join(argv)} exited {result.returncode}\n{result.stdout}{result.stderr}')
    return result


def cli_json(binary, *args):
    result = command(binary, '--json', *args)
    reply = json.loads(result.stdout)
    require(reply.get('schema') == 'crt-cli.bootstrap-result' and reply.get('ok') is True,
            f'Invalid CLI result for {args[0]}')
    return reply['data'], result.stderr


def asset(repo, tag, name, directory, cache):
    dest = directory / name
    if cache is not None:
        shutil.copyfile(cache / name, dest)
    else:
        url = f'https://github.com/webos21/{repo}/releases/download/{quote(tag, safe="")}/{quote(name)}'
        command('curl', '--fail', '--silent', '--show-error', '--location', '--proto', '=https',
                '--proto-redir', '=https', '--retry', '3', '--connect-timeout', '15', '--max-time', '180',
                '--output', dest, url)
    return dest


def signed_asset(repo, tag, name, directory, cache, key, expected=None):
    payload = asset(repo, tag, name, directory, cache)
    signature = asset(repo, tag, name + '.sig', directory, cache)
    if expected is not None:
        require(digest(payload) == expected, f'SHA-256 mismatch for {name}')
    command('openssl', 'dgst', '-sha256', '-verify', key, '-sigopt', 'rsa_padding_mode:pss',
            '-sigopt', 'rsa_pss_saltlen:32', '-sigopt', 'rsa_mgf1_md:sha256', '-signature', signature, payload)
    print(f'Verified {repo} {tag}/{name}', flush=True)
    return payload


def install_cli(pin, work, cache, key):
    directory = work / 'cli-release'
    directory.mkdir()
    archive = signed_asset('crt-cli', pin['tag'], pin['archive'], directory, cache, key, pin['archive_sha256'])
    sums = signed_asset('crt-cli', pin['tag'], pin['checksums'], directory, cache, key)
    require(sums.read_text().split() == [pin['archive_sha256'], archive.name], 'CLI checksum record mismatch')
    with tarfile.open(archive) as bundle:
        bundle.extractall(work, filter='data')
    binary = work / 'crt-cli' / ('crt-cli.exe' if os.name == 'nt' else 'crt-cli')
    require(command(binary, '--version').stdout.strip() == f"crt-cli {pin['version']}", 'CLI version mismatch')
    return binary


def install_sdk(binary, profile, pin, target, work, cache, key, publisher_sha):
    directory = work / profile
    directory.mkdir()
    files = {role: signed_asset('crt', pin['tag'], pin[role], directory, cache, key, pin[f'{role}_sha256'])
             for role in ('manifest', 'contract', 'archive')}
    manifest = json.loads(files['manifest'].read_text())
    require((manifest['profile'], manifest['version'], manifest['target']) == (profile, pin['version'], target),
            f'{profile} SDK manifest describes a different release')
    assets = {entry['name']: entry for entry in manifest['assets']}
    for role in ('archive', 'contract'):
        item = assets[pin[role]]
        require(item['sha256'] == pin[f'{role}_sha256'] and item['size'] == files[role].stat().st_size,
                f'{profile} {role} differs from its signed release manifest')
    archive = assets[pin['archive']]
    require(archive['contract'] == pin['contract'], f'{profile} SDK names a different contract')
    install = archive['install']
    require((install['stage'], install['content_sha256']) == (pin['stage'], pin['content_sha256']),
            f'{profile} SDK install identity mismatch')

    cli_json(binary, 'sdk', 'install', '--archive', files['archive'], '--release-manifest', files['manifest'],
             '--release-manifest-sha256', pin['manifest_sha256'], '--publisher-key', key,
             '--publisher-key-spki-sha256', publisher_sha, '--signature', directory / (pin['archive'] + '.sig'))
    sdk_id = f"{pin['version']}-{pin['content_sha256'][:12]}"
    cli_json(binary, 'sdk', 'verify', sdk_id)
    records, _ = cli_json(binary, 'sdk', 'list')
    sdk = next(item for item in records['sdks'] if item['directory'] == sdk_id)
    require(sdk['profile'] == profile and sdk['stage'] == pin['stage'] and sdk['has_contract'],
            f'Installed {profile} SDK is missing its expected configuration')
    return Path(sdk['path']), json.loads(files['contract'].read_text())


def copy_item(source, dest):
    dest.parent.mkdir(parents=True, exist_ok=True)
    if source.is_dir():
        shutil.copytree(source, dest, symlinks=True)
    else:
        shutil.copy2(source, dest)


def load_pins(host):
    pins = json.loads((SCRIPTS / 'acceptance-pins.json').read_text(encoding='utf-8'))
    key = SCRIPTS / 'crt-release-publisher.pub'
    der = subprocess.check_output(['openssl', 'pkey', '-pubin', '-in', key, '-outform', 'DER'])
    publisher_sha = pins['publisher_spki_sha256']
    require(hashlib.sha256(der).hexdigest() == publisher_sha, 'Publisher key fingerprint mismatch')
    return pins['hosts'][host], key, publisher_sha


def prepare_project(project, local):
    source = SCRIPTS.parent / project.path
    for name in ('crt.json', 'crt.lock', 'include', 'src', 'assets'):
        if (source / name).exists():
            copy_item(source / name, local / name)
    require(json.loads((local / 'crt.lock').read_text())['state'] == 'unresolved',
            f'{project.name}: expected an unbound project lock')
    return json.loads((local / 'crt.json').read_text())


def verify_test_outcomes(project, manifest, outcomes):
    require({test['name'] for test in outcomes} == {test['name'] for test in manifest['tests']} and
            all(test['exit_code'] == 0 and not test['timed_out'] for test in outcomes),
            f'{project.name}: test outcomes did not pass')


def smoke_project(cli, project, local, pin, target):
    run_args = ['--', *project.arguments] if project.arguments else []
    run, output = cli_json(cli, 'run', '--project', local, *run_args)
    require(run['outcomes'][0]['exit_code'] == 0 and not run['outcomes'][0]['timed_out'] and project.marker in output,
            f'{project.name}: unexpected SDK-store smoke output: {output}')
    selected = run['selection']
    require((selected['target'], selected['sdk_content_sha256'], selected['contract_sha256']) ==
            (target, pin['content_sha256'], pin['contract_sha256']), f'{project.name}: build used different SDK inputs')
    print(output.strip(), flush=True)
    return output.strip()


def complete_web_links(sdk, bundle):
    # The SDK's private Web tree links some libraries into the SDK's top-level lib/.
    pending = [path for path in bundle.rglob('*') if path.is_symlink()]
    seen = set()
    while pending:
        link = pending.pop()
        if link in seen:
            continue
        seen.add(link)
        value = os.readlink(link)
        target = Path(os.path.abspath(link.parent / value))
        require(not os.path.isabs(value) and target.is_relative_to(bundle), f'Web symlink escapes its bundle: {link}')
        if not target.exists() and not target.is_symlink():
            relative = target.relative_to(bundle)
            require(relative.parts[0] == 'lib', f'Unexpected external Web library path: {relative}')
            source = sdk / relative
            require(source.resolve(strict=True).is_relative_to(sdk.resolve()) and source.is_file(),
                    f'Missing verified SDK library: {relative}')
            target.parent.mkdir(parents=True, exist_ok=True)
            if source.is_symlink():
                target.symlink_to(os.readlink(source))
            else:
                copy_item(source, target)
        if target.is_symlink():
            pending.append(target)


def stage_package(project, local, app, sdk, contract, pin, cli_pin, staging, output):
    bundle = staging / project.name
    copy_item(app, bundle / 'libexec/app' / app.name)
    if (local / 'assets').is_dir():
        copy_item(local / 'assets', bundle / 'assets')
    copy_item(sdk / 'LICENSE.md', bundle / 'SDK-LICENSE.md')
    copy_item(sdk / 'share/licenses', bundle / 'share/licenses')
    copy_item(Path('/checkout/LICENSE'), bundle / 'LICENSE')

    launcher = ['#!/bin/sh', 'set -eu', 'bundle_dir=$(cd -- "$(dirname -- "$0")" >/dev/null && pwd -P)']
    if project.web:
        full = contract['full']
        web = full['web_runtime']
        resource_paths = [web['process_directory'], web['font_directory'], web['fontconfig']]
        resource_paths.extend(path for path in web['records'].values() if not path.startswith('share/licenses/'))
        # The Web host links the shared CRTWeb library even when the app is static.
        resource_paths.extend(full['components']['crtweb']['linkage']['shared']['shared_runtime'])
        for path in sorted(set(resource_paths)):
            copy_item(sdk / path, bundle / path)
        complete_web_links(sdk, bundle)
        for name, path in {
            'CRTWEB_HOST': web['workers']['crtweb_host'], 'CRTWEB_PROCESS_DIR': web['process_directory'],
            'CRTWEB_PRIVATE_LIB_DIR': web['private_library_directory'], 'CRTWEB_FONT_DIR': web['font_directory'],
            'FONTCONFIG_FILE': web['fontconfig'],
        }.items():
            launcher.append(f'export {name}="$bundle_dir/{path}"')
    launcher.append(f'exec "$bundle_dir/libexec/app/{app.name}" "$@"')
    entry = bundle / 'run'
    entry.write_text('\n'.join(launcher) + '\n', encoding='utf-8')
    entry.chmod(0o755)
    write_json(bundle / 'package.json', {
        'project': project.name, 'host': 'linux-x86_64', 'entry': 'run',
        'sdk': f"https://github.com/webos21/crt/releases/tag/{quote(pin['tag'], safe='')}",
        'sdk_content_sha256': pin['content_sha256'], 'cli_release': cli_pin['tag'],
    })
    for path in bundle.rglob('*'):
        if path.is_symlink():
            require(not os.path.isabs(os.readlink(path)) and path.resolve(strict=True).is_relative_to(bundle),
                    f'Symlink leaves the package: {path}')

    archive = output / f'{project.name}.tar.gz'
    with tempfile.NamedTemporaryFile(dir=output, prefix=f'.{project.name}-', delete=False) as file:
        pending = Path(file.name)
        try:
            with tarfile.open(fileobj=file, mode='w:gz', compresslevel=3) as stream:
                stream.add(bundle, arcname=project.name)
            file.close()
            pending.chmod(0o644)
            pending.replace(archive)
        finally:
            pending.unlink(missing_ok=True)
    checksum = digest(archive)
    archive.with_suffix('.gz.sha256').write_text(f'{checksum}  {archive.name}\n', encoding='utf-8')
    shutil.rmtree(bundle)
    return {'name': archive.name, 'sha256': checksum, 'bytes': archive.stat().st_size}


def build_projects(suite, output, cache):
    output.mkdir(parents=True, exist_ok=True)
    require((platform.system(), platform.machine()) == ('Linux', 'x86_64'), 'Unexpected package builder host')
    pins, key, publisher_sha = load_pins('linux-x64')
    result = {'host': 'linux-x86_64', 'suite': suite, 'cli': pins['cli']['tag'],
              'os_release': platform.freedesktop_os_release()['PRETTY_NAME'],
              'compiler': command('clang', '--version').stdout.splitlines()[0],
              'packages': {}, 'projects': {}}
    with tempfile.TemporaryDirectory(prefix='crt-sdk-build-') as scratch:
        work = Path(scratch)
        cli = install_cli(pins['cli'], work, cache / 'cli' if cache else None, key)
        initial, _ = cli_json(cli, 'sdk', 'list')
        require(not initial['sdks'], 'The builder SDK store must start empty')
        store = Path(initial['store'])
        sdks = {}
        projects = []
        for project in SUITES[suite]:
            local = work / 'projects' / project.name
            manifest = prepare_project(project, local)
            profile = manifest['sdk']['profile']
            pin = pins['sdk'][profile]
            if profile not in sdks:
                sdks[profile] = install_sdk(cli, profile, pin, pins['target'], work,
                                            cache / profile if cache else None, key, publisher_sha)
            target = next(item for item in manifest['targets'] if item.get('kind', 'executable') == 'executable')
            require(target.get('runtime_linkage', 'static') == 'static', 'Packaging expects a static app target')
            print(f'Building {project.name} with the freshly installed SDK', flush=True)
            cli_json(cli, 'build', '--project', local, '--sdk', pin['content_sha256'],
                     '--cc', '/usr/bin/clang', '--cxx', '/usr/bin/clang++',
                     '--linker', '/usr/bin/ld.lld', '--ar', '/usr/bin/llvm-ar')
            projects.append((project, local, manifest, target))

        relocated_store = work / 'relocated-sdks'
        store.rename(relocated_store)
        store.symlink_to(relocated_store, target_is_directory=True)
        for sdk, _ in sdks.values():
            require(sdk.resolve().parent == relocated_store, f'SDK did not move: {sdk}')
            cli_json(cli, 'sdk', 'verify', sdk.name)
        result['sdk_store_relocated'] = True

        for project, local, manifest, target in projects:
            profile = manifest['sdk']['profile']
            pin = pins['sdk'][profile]
            sdk, policy = sdks[profile]
            lock = (local / 'crt.lock').read_bytes()
            shutil.rmtree(local / 'out')
            print(f'Rebuilding, testing and running {project.name} after SDK relocation', flush=True)
            built, _ = cli_json(cli, 'build', '--project', local)
            report, _ = cli_json(cli, 'test', '--project', local)
            outcomes = report['outcomes']
            verify_test_outcomes(project, manifest, outcomes)
            app_output = smoke_project(cli, project, local, pin, pins['target'])
            require((local / 'crt.lock').read_bytes() == lock, f'{project.name}: SDK relocation changed its project lock')
            app = Path(built['executable'])
            require(app == local / 'out/native' / target['name'], f'{project.name}: unexpected application path')
            result['projects'][project.name] = {'sdk': pin['tag'], 'lock': json.loads(lock),
                                                'tests': outcomes, 'smoke_output': app_output}
            result['packages'][project.name] = stage_package(project, local, app, sdk, policy, pin,
                                                              pins['cli'], work / 'staging', output)
        write_json(output / 'build-results.json', result)


def native_tools(host, llvm_bin):
    roles = ('--cc', '--cxx', '--linker', '--ar')
    if host == 'macos-arm64':
        sdk = command('xcrun', '--sdk', 'macosx', '--show-sdk-path').stdout.strip()
        paths = [command('xcrun', '--find', name).stdout.strip() for name in ('clang', 'clang++', 'ld', 'ar')]
        args = ['--os-sdk', sdk]
    else:
        require(llvm_bin is not None, 'Use --llvm-bin to select the LLVM installation on Linux and Windows')
        names = ('clang', 'clang++', 'ld.lld', 'llvm-ar')
        if host.startswith('win-'):
            arch = 'x64' if host == 'win-x64' else 'arm64'
            kits = Path(os.environ.get('ProgramFiles(x86)', 'C:/Program Files (x86)')) / 'Windows Kits/10/Lib'
            libraries = sorted(kits.glob(f'*/um/{arch}/kernel32.lib'),
                               key=lambda path: tuple(map(int, path.parents[2].name.split('.'))))
            require(libraries, f'Missing Windows {arch} SDK import libraries')
            args = ['--os-sdk', libraries[-1].parent]
            names = [name + '.exe' for name in names]
        else:
            args = []
        paths = [llvm_bin.resolve() / name for name in names]
    require(all(Path(path).is_file() for path in paths), f'Missing native tool: {paths}')
    for flag, path in zip(roles, paths):
        args.extend((flag, path))
    return args, command(paths[0], '--version').stdout.splitlines()[0]


def verify_native(suite, output, cache, host, llvm_bin):
    machine = platform.machine().lower()
    actual = HOSTS.get((platform.system(), ARCHITECTURES.get(machine, machine)))
    require(actual == host, f'Expected native host {host}, found {platform.system()}/{machine}')
    output.mkdir(parents=True, exist_ok=True)
    require(not any(output.iterdir()), f'Output directory must be empty: {output}')
    pins, key, publisher_sha = load_pins(host)
    tool_args, compiler = native_tools(host, llvm_bin)
    result = {'host': host, 'os_release': platform.platform(), 'compiler': compiler,
              'tools': list(map(str, tool_args)), 'suite': suite, 'cli': pins['cli']['tag'], 'projects': {}}
    failures = []
    with tempfile.TemporaryDirectory(prefix='crt-', dir=output.parent) as scratch:
        work = Path(scratch)
        home = work / 'home'
        home.mkdir()
        os.environ['USERPROFILE' if os.name == 'nt' else 'HOME'] = str(home)
        # CLI 0.7.0 forwards TMPDIR. Its Windows app environment omits TEMP and TMP.
        os.environ.update(TMPDIR=str(work), TEMP=str(work), TMP=str(work))
        cli = install_cli(pins['cli'], work, cache / 'cli' if cache else None, key)
        initial, _ = cli_json(cli, 'sdk', 'list')
        require(not initial['sdks'] and Path(initial['store']).resolve().is_relative_to(home),
                'The native SDK store must be empty and under the isolated home')
        installed = set()
        for project in SUITES[suite]:
            local = work / 'projects' / project.name
            manifest = prepare_project(project, local)
            profile = manifest['sdk']['profile']
            pin = pins['sdk'][profile]
            if profile not in installed:
                install_sdk(cli, profile, pin, pins['target'], work, cache / profile if cache else None,
                            key, publisher_sha)
                installed.add(profile)
            record = {'sdk': pin['tag']}
            result['projects'][project.name] = record
            print(f'Building {project.name} on {host}', flush=True)
            try:
                cli_json(cli, 'build', '--project', local, '--sdk', pin['content_sha256'], *tool_args)
                record['lock'] = json.loads((local / 'crt.lock').read_text())
            except (VerificationError, ValueError, subprocess.SubprocessError) as error:
                record['build_error'] = str(error)
                failures.append(f'{project.name} build')
                print(error, file=sys.stderr, flush=True)
                continue
            for mode in ('test', 'smoke'):
                try:
                    if mode == 'test':
                        report, _ = cli_json(cli, 'test', '--project', local)
                        verify_test_outcomes(project, manifest, report['outcomes'])
                        record['tests'] = report['outcomes']
                    else:
                        record['smoke_output'] = smoke_project(cli, project, local, pin, pins['target'])
                except (VerificationError, ValueError, subprocess.SubprocessError) as error:
                    record[f'{mode}_error'] = str(error)
                    failures.append(f'{project.name} {mode}')
                    print(error, file=sys.stderr, flush=True)
            write_json(output / 'native-results.json', result)
        write_json(output / 'native-results.json', result)
    require(not failures, f'Native verification failed: {", ".join(failures)}')


def bundle_workers(bundle):
    children = {}
    directory = bundle / 'libexec/crtweb'
    for proc in Path('/proc').iterdir():
        if not proc.name.isdigit():
            continue
        try:
            executable = Path(os.readlink(proc / 'exe'))
            if executable.parent != directory:
                executable = Path(os.fsdecode((proc / 'cmdline').read_bytes().split(b'\0', 1)[0]))
        except OSError:
            continue
        if executable.parent == directory and executable.name in WORKERS:
            children[int(proc.name)] = executable.name
    return children


def replay_bundle(project, bundle, outside):
    cache = outside / 'cache'
    cache.mkdir()
    env = {'PATH': os.defpath, 'TMPDIR': str(outside), 'XDG_CACHE_HOME': str(cache), 'LC_ALL': 'C'}
    with tempfile.TemporaryFile() as log:
        process = subprocess.Popen([bundle / 'run', *project.arguments], cwd=outside, env=env,
                                   stdout=log, stderr=subprocess.STDOUT, start_new_session=True)
        workers = {}
        try:
            deadline = time.monotonic() + 100
            while process.poll() is None:
                require(time.monotonic() < deadline, f'{project.name}: package launch timed out')
                if project.web:
                    workers.update(bundle_workers(bundle))
                time.sleep(0.02)
        finally:
            if process.poll() is None:
                os.killpg(process.pid, signal.SIGKILL)
                process.wait()
        log.seek(0)
        output = log.read().decode(errors='replace')
    print(output.strip(), flush=True)
    require(process.returncode == 0 and project.marker in output, f'{project.name}: relocated app smoke failed')
    if project.web:
        require(set(workers.values()) == WORKERS, f'{project.name}: did not observe all packaged Web workers: {workers}')
        require(not bundle_workers(bundle) and not any(Path(f'/proc/{pid}').exists() for pid in workers),
                f'{project.name}: packaged Web worker survived shutdown')
        print(f'{project.name}: observed and reaped {", ".join(sorted(WORKERS))}', flush=True)


def replay_packages(suite, artifacts):
    require(not Path('/checkout').exists() and not Path('/root/.crt/sdks').exists() and not shutil.which('clang'),
            'The replay requires the runtime-only image')
    metadata = json.loads((artifacts / 'build-results.json').read_text())
    require(metadata['suite'] == suite, 'Package suite mismatch')
    for project in SUITES[suite]:
        record = metadata['packages'][project.name]
        archive = artifacts / f'{project.name}.tar.gz'
        require(archive.name == record['name'] and digest(archive) == record['sha256'], 'Packaged artifact checksum mismatch')
        with tempfile.TemporaryDirectory(prefix='crt-replay-') as scratch:
            sandbox = Path(scratch)
            relocated = sandbox / 'relocated packages'
            outside = sandbox / 'outside the bundle'
            relocated.mkdir()
            outside.mkdir()
            with tarfile.open(archive) as stream:
                stream.extractall(relocated, filter='data')
            replay_bundle(project, relocated / project.name, outside)
        print(f'PASS relocated {project.name}', flush=True)


def verify(suite, output, cache):
    script = Path(__file__).resolve()
    repo = script.parents[1]
    output.mkdir(parents=True, exist_ok=True)
    require(not any(output.iterdir()), f'Output directory must be empty: {output}')
    isolation = ['--platform', 'linux/amd64', '--cap-drop', 'ALL', '--security-opt', 'no-new-privileges']
    image = {stage: f'crt-examples-acceptance-{stage}:linux-x64' for stage in ('builder', 'runtime')}
    for stage, tag in image.items():
        with (script.parent / 'acceptance.Dockerfile').open('rb') as recipe:
            subprocess.run(['docker', 'build', '--platform', 'linux/amd64', '--target', stage, '--tag', tag, '-'],
                           stdin=recipe, check=True)

    def mount(source, target):
        return ['--mount', f'type=bind,source={source},target={target},readonly']

    cache_mount = mount(cache, '/release-cache') if cache else []
    cache_option = ['--release-cache', '/release-cache'] if cache else []
    builder = command('docker', 'create', *isolation, *mount(repo, '/checkout'), *cache_mount,
                      image['builder'], 'python3', '-u', '/checkout/scripts/verify-examples.py', 'build',
                      '--suite', suite, '--output', '/artifacts', *cache_option).stdout.strip()
    try:
        result = subprocess.run(['docker', 'start', '--attach', builder])
        # Copy artifacts as the Docker client user, including any completed bundles from a failed build.
        subprocess.run(['docker', 'cp', f'{builder}:/artifacts/.', output], check=result.returncode == 0)
        result.check_returncode()
    finally:
        subprocess.run(['docker', 'rm', '--force', builder], stdout=subprocess.DEVNULL)

    launch = ['docker', 'run', '--rm', *isolation, '--network', 'none', '--read-only',
              '--tmpfs', '/tmp:rw,exec,nosuid,nodev,size=1g',
              *mount(script, '/verify-examples.py'), *mount(output, '/artifacts'), image['runtime'],
              'python3', '-u', '/verify-examples.py', 'replay', '--suite', suite, '--output', '/artifacts']
    with (output / 'relocation.log').open('w', encoding='utf-8') as log:
        with subprocess.Popen(launch, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True) as process:
            for line in process.stdout:
                print(line, end='', flush=True)
                log.write(line)
            require(process.wait() == 0, 'Relocated package replay failed')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('phase', choices=('verify', 'native', 'build', 'replay'))
    parser.add_argument('--suite', choices=SUITES, default='all')
    parser.add_argument('--output', type=Path, required=True)
    parser.add_argument('--release-cache', type=Path, help='Pre-downloaded signed assets under cli/, dev/ and full/')
    parser.add_argument('--host', choices=HOSTS.values(), help='Required native host for the native phase')
    parser.add_argument('--llvm-bin', type=Path, help='Directory with the native LLVM tools on Linux and Windows')
    args = parser.parse_args()
    output = args.output.resolve()
    cache = args.release_cache.resolve() if args.release_cache else None
    try:
        if args.phase == 'verify':
            verify(args.suite, output, cache)
        elif args.phase == 'native':
            require(args.host is not None, 'Use --host for native verification')
            verify_native(args.suite, output, cache, args.host, args.llvm_bin)
        elif args.phase == 'build':
            build_projects(args.suite, output, cache)
        else:
            replay_packages(args.suite, output)
    except (VerificationError, OSError, ValueError, subprocess.SubprocessError, tarfile.TarError) as error:
        parser.exit(1, f'Acceptance failed: {error}\n')


if __name__ == '__main__':
    main()
