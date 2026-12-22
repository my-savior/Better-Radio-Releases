[返回首页](README.md)

# 致谢与许可

感谢 **YunxiRamito** 提供的架构思路。

## 音乐与游戏接口

| 项目 | 在 Better Radio 中的用途 |
| --- | --- |
| [YetEaseMusic](https://github.com/Gloridust/YetEaseMusic) · Gloridust / Ethan Zou | 2.0 的音乐服务基于该项目 0.2.14 的 `ncm-api`、`ncm-core` 和 `ncm-player`，用于网易云音乐接入、曲库与播放。[MIT 许可](docs/notices/YetEaseMusic-LICENSE.txt) |
| [VISE](https://github.com/letilav0/VISE) · letilav0 | 在使用 VISE 的环境中，通过 Game UI SDK 对接电台名称与图标。[SDK 0.9.5 许可](docs/notices/VISE-SDK-NOTICE.txt) |
| [SDL](https://github.com/libsdl-org/SDL) | SDL3 提供手柄支持，按游戏环境选用。 |
| [Symphonia](https://github.com/pdeljanov/Symphonia) 与 [CPAL](https://github.com/RustAudio/cpal) | 音频解码和输出。Better Radio 在播放器和游戏供音之间加入了输出适配。[CPAL 许可](docs/notices/CPAL-LICENSE.txt) |

音乐服务还使用了 [Tokio](https://github.com/tokio-rs/tokio)、[Crossbeam](https://github.com/crossbeam-rs/crossbeam)、[rtrb](https://github.com/mgeier/rtrb)、[Serde](https://github.com/serde-rs/serde)、[reqwest](https://github.com/seanmonstar/reqwest)、[rustls](https://github.com/rustls/rustls) 和 [qrcode-rust](https://github.com/kennytm/qrcode-rust) 等项目。感谢 [Electron](https://github.com/electron/electron) 对早期播放器的支持。

## 设计与技术参考

- [朔方 · Veyra Localization Plus](https://github.com/liusihang/Veyra-LocalizationPlus) 提供了双语歌词的设计灵感。
- [c4k3ss · GTA VI Spotify Radio](https://github.com/c4k3ss/GTA-VI-Spotify-Radio) 提供了自定义电台的技术参考。
- [xw66 · Cloud Music Overlay for Forza Horizon](https://github.com/xw66/Cloud-Music-overlay-for-Forza-Horizon) 提供了歌曲封面 HUD 的设计参考。
- [fxceless · bbc-mods](https://github.com/fxceless/bbc-mods) 提供了游戏内菜单与交互参考。

## 图标与字体

- **界面图标**使用了 [Lucide](https://github.com/lucide-icons/lucide) 的作品，其中部分图标源自 Cole Bemis 的 [Feather](https://github.com/feathericons/feather)。[查看版权声明及许可](docs/notices/Lucide-NOTICE.txt)
- **随包字体**包括 Adobe 的 [思源黑体 SC](https://github.com/adobe-fonts/source-han-sans)（[许可](docs/notices/OFL-SourceHanSans.txt)）和 The Roboto Project Authors 的 [Roboto Condensed](https://github.com/googlefonts/roboto-3-classic)（[许可](docs/notices/OFL-RobotoCondensed.txt)）。
- **可选字体**包括霞鹜的 [霞鹜文楷](https://github.com/lxgw/LxgwWenKai)、[霞鹜漫黑](https://github.com/lxgw/LxgwMarkerGothic) 和 TrionesType 的 [朱雀仿宋](https://github.com/TrionesType/zhuque)。宋体、楷体使用本机已有字体。

感谢每一位帮忙测试不同整合包、显卡和手柄的玩家。你们发来的版本号、截图和复现步骤，让我们找到了只在部分环境中出现的选台和播放问题。
