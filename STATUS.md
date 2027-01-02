# Project status

Reviewed on **2027-01-02** at Examples `dd0710c`, CRT `317d49bc`, CLI
`1faadd9` and VS Code extension `1c5ddaa`. Acceptances use the published
CLI 0.7.0, Dev SDK 0.6.0 and Full SDK 0.6.0 serial 2, not those source
checkouts. VSIX 0.5.0 is the published editor input.

## Current coverage

| Mode | Verified scope |
| --- | --- |
| Hosted native, headless | All nine examples and Showcase passed native build, test and smoke on Linux x64/arm64, macOS arm64 and Windows x64/arm64. [Five-host runs](docs/acceptance/native-ci.md) |
| Relocated packages | All nine examples and the Showcase passed the offline Linux/x86_64 runtime replay. No other host has a package relocation result. [Distribution](docs/acceptance/ex-05-distribution.md#github-actions) |
| Linux/x86_64 desktop | Five GUI projects ran on Wayland/Vulkan. Input, close and Web worker cleanup were observed; resize was confirmed by the user separately. [Native replay](docs/acceptance/linux-x64.md#interactive-run) |
| macOS/arm64 desktop and editor | Native graphics/UI, media/Web and Showcase passed, including local and HTTP media in Showcase. The published VSIX replay covered Showcase Build/Run, database export and clangd. [Showcase replay](docs/acceptance/ex-04-showcase.md) |
| Windows/x64 desktop | Results differed by machine. One had GPU selection and Web worker failures; the second passed Graphics, Media and UI but WebView text was missing in Web and Showcase. The headless title/background check did not detect that defect. [Two native replays](docs/acceptance/windows-x64.md) |

There is no desktop or editor acceptance on Linux/arm64 or Windows/arm64
in this repository. Latest documentation-only CI checks do not rerun the
native matrix. See [compatibility](docs/compatibility.md#verified-coverage)
for host pins and [TODO](TODO.md) for the Windows follow-ups.
