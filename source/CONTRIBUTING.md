# Contributing

Start with a small failing example. Tell us what a player sees and what changes when one variable changes. A test with invented data is ideal.

## Reports

- Name the launcher or port, Better Radio channel and version, VISE and PhoneKit versions where relevant. Mark any unknown value as unknown.
- Describe which mod loads first if you can observe it, how the app was installed, and which icon, action, audio or label changed. Include a run without Better Radio if available. No need to reorder someone’s installation.
- Distinguish a model result, source observation and a game observation. Report what is still untested.
- Redact local paths, personal identifiers and account data. Do not attach full logs, game files, music, keys, private reports or proprietary assets.

## Changes here

Use a small branch and explain one behavior per pull request. Run the applicable command in the [README](README.md). Include a negative case and note any Windows or in-game checks you could not run. Keep tests offline. Describe changes to the original readers in [NOTICE](NOTICE.md).

Only submit work you may contribute under [AGPL-3.0-only](LICENSE). Keep existing author and license notices. Before proposing a new dependency, explain its license and why the current test tools are insufficient.

## Working with other projects

A problem report and an independently written test case are often useful before an API change. Follow each receiving project’s [VISE](https://github.com/letilav0/VISE/blob/main/CONTRIBUTING.md) or [PhoneKit](https://github.com/dazacode/phone-kit/blob/main/CONTRIBUTING.md) contribution rules. Link the observation and write a focused change under terms the target project accepts. Do not paste AGPL-covered code into a differently licensed project based on this repository's permission alone.
