# Better Radio

在 GTA VI 的电台栏里选择 **网易云音乐**，就能听自己的歌单。喜欢的原版电台也还在。

**[下载 Better Radio 1.1.9 · Windows x64 · 15.50 MiB](https://github.com/weiyechen923/Better-Radio-Releases/releases/download/v1.1.9/Better-Radio.exe)**　·　[国内下载](https://better-radio-1554973820.cos.ap-chengdu.myqcloud.com/releases/1.1.9/Better-Radio.exe)　·　[一页使用指南](docs/Better-Radio-Guide.pdf)　·　[发行说明](https://github.com/weiyechen923/Better-Radio-Releases/releases/latest)　·　作者 [@wish_u_w](https://space.bilibili.com/20547040)

**1.1.9 适配魔改增强版 Vodka 0.7.7。** 支持 pro077-lmb2 发行包。

**1.1.6 新增「问题反馈」。** 点击管理器右上角「问题反馈」，就能提交问题或建议。联系方式选填。从 1.1.5 升级只需更新管理器。

**1.1.5 新增 Vodka 性能增强版 0.7.6 和 0.7.7 支持（仅测试）。** 在「游戏环境」里重新扫描，或选择含 `移植启动器.exe` 的外层文件夹。已关联 `XDGAME\VODKA` 的玩家无需重复添加。

**VIctory Bogdy 仅测试。** [查看测试说明和反馈](https://github.com/weiyechen923/Better-Radio-Releases/issues/1)。

只需下载 `Better-Radio.exe`。已安装的玩家请看[怎样更新](#怎样更新)。

## 第一次使用

1. 退出游戏，把 `Better-Radio.exe` 放到方便找到的文件夹，双击打开。在「游戏环境」找到常用的运行器，点「安装」。没找到时，点「添加环境」手动选择目录。
2. 按提示下载音乐组件。国内玩家可以选「国内镜像下载」。在「音乐来源」登录网易云音乐，选好歌单，关闭账号窗口。
3. 从原来的启动器进入游戏。上车打开电台栏，选择「网易云音乐」。以后玩游戏时可以关掉 Better Radio 管理器。

首次安装下载约 151 MiB 的音乐组件和约 14 MiB 的字体，所有游戏环境共用。无需另装网易云音乐客户端。若字体下载失败，可以把[离线字体包](https://github.com/weiyechen923/Better-Radio-Releases/releases/download/lyrics-fonts-v1/Better-Radio-Fonts-v1.zip)放在管理器旁边再试，无需解压。

![Better Radio 管理器首次设置](images/manager.png)

## 在游戏里听歌

- **切歌、暂停、调音量**　打开电台栏并选中网易云音乐，按屏幕提示操作。键盘和手柄的电台栏按键都能改，提示会跟着变化。
- **选歌、换歌单**　默认按 `F2` 打开音乐面板。在播放队列里点歌，或点左侧「选择歌单」。手柄组合键可在「设置 → 面板与提示」里设置。
- **看歌词**　在「设置 → 歌词」里选择静态或滚动，勾选「隐藏歌名」或「隐藏歌词」即可隐藏对应内容。两项都勾选就关闭右侧显示。手动调整歌名高度后，点「跟随歌词」可恢复固定间距。有译文时会显示双语。调整样式、位置和时间偏移时，右侧会实时预览。
- **调整歌曲信息**　在面板设置里调整左侧封面的位置、大小和切歌提示。新安装默认只在手动切歌时提示，也可在「歌词」页打开「左侧歌曲信息常显」。
- **切回来接着听**　在管理器「设置」中关闭「切台后继续播放」，切台或关台时音乐会暂停。打开这项设置，歌单会在后台静默播放。

![游戏内音乐面板预览，使用示例歌曲](images/panel.png)

## 游戏环境

| 运行器 | 本版识别的版本 |
| --- | --- |
| Vodka 原版 | 0.7.0 至 0.7.7 |
| Vodka 魔改增强版 | 0.7.7（pro077-lmb2），使用配套的启动器和内核 |
| Vodka 性能增强版（仅测试） | 0.7.6、0.7.7，使用配套的移植启动器和内核，游戏内表现待验证 |
| LarpCity | 1.3.1，NVIDIA、AMD、Intel Arc，含 AMD rc.3 UPDATE。新增 1.4 rc.2（AMD、Intel Arc、NVIDIA 的 FULL 和 UPDATE，仅测试） |
| Larp More Better（LMB） | 0.6.3 和 0.6.0（通用版、Zen 5，待实机验证）、0.5.0、0.5.1，以及 0.5.2 Hotfix 和 0.5.3 的实验版 |
| Jaxe AMD | 2026.12.15.1 至 2026.12.15.3、2026.12.16.1、2026.12.17.1，测试支持。请在原装启动器的 System 页开启 Mods |
| VIctory Bogdy（仅测试） | 2.5.0 和 2.4.0。选择启动器目录或含 `victory-amd.exe` 的对应版本目录，无需改名。菜单默认使用 F2，可在环境卡片改用 F8，面板按键由所有环境共用。 |

LMB 0.6.3 建议解压到新目录，添加新目录后点「安装」，不要复制旧着色器缓存。可在「游戏环境 → 批量移除」清理旧目录的关联，已安装的电台和游戏文件都会保留。

不同显卡和手柄的实测覆盖有所不同，Jaxe 仍待 AMD 玩家实测。遇到「版本待核对」时请保留原文件，并反馈运行器版本。

## 怎样更新

1. **先更新管理器。** 用 1.0.0 至 1.0.2 的玩家请退出旧管理器，将下载的 EXE 改成原来的文件名（通常是 `Better Radio.exe`），放回原目录覆盖。以后可直接在左下角「版本与更新」点「立即更新」。
2. **再看「游戏环境」。** 请先退出游戏，再点列表上方的 **「更新插件」**。只需点一次，所有支持的已安装环境都会一起更新，账号、歌单和偏好会保留。未安装的环境和无法核对的文件不会被改动。

从 1.0.3 起，已从网盘下载新版的玩家也可点「从文件更新」，选择下载的 EXE。管理器会验证文件，自动替换并重新打开。更新管理器不用重新下载指南或音乐组件。

1.0.12 起，点击管理器右上角「公告 → 刷新」查看最新消息。也可以开启「启动时获取公告」，未读数量会显示在铃铛旁边。1.0.13 起，打开公告窗口后，列表中的公告会自动标为已读。

## 常见问题

**用运行器的 UPDATE 包升级后，还要重装电台吗？**

先在「游戏环境」重新扫描。显示「已安装」就可继续使用，显示「可更新」就点一次「更新插件」。如果出现「版本待核对」，请先确认运行器版本，保留现有文件并反馈。换到新目录时，需要在新目录安装一次。

**播放队列是空的怎么办？**

在音乐面板里打开「账号管理」确认登录，再点「选择歌单」播放一首歌。

**怎样卸载？**

退出游戏和账号窗口。在「游戏环境」卸载各个目录里的电台，再到「设置 → 卸载与诊断」卸载共享音乐组件。最后关闭管理器，删除管理器 EXE。「解除关联」只会从列表中隐藏目录。

**遇到问题如何反馈？**

点击管理器右上角「问题反馈」，选择类别，写下运行器版本、操作步骤和遇到的提示。需要回复时，可以留下 QQ、微信或邮箱。管理器无法打开时，也可以联系作者 [@wish_u_w](https://space.bilibili.com/20547040)。需要时可从「卸载与诊断」导出诊断报告，发送前请自行检查。请勿分享密码、验证码或原始账号数据。

## 致谢

- [朔方](https://github.com/liusihang/Veyra-LocalizationPlus) — 双语歌词设计灵感
- [c4k3ss](https://github.com/c4k3ss/GTA-VI-Spotify-Radio) — 自定义电台技术参考
- [xw66](https://github.com/xw66/Cloud-Music-overlay-for-Forza-Horizon) — 歌曲封面 HUD 设计参考
- [fxceless](https://github.com/fxceless/bbc-mods) — 游戏内菜单与交互参考

### 开源组件与字体

- **开源组件**　[Electron](https://github.com/electron/electron)、[SDL](https://github.com/libsdl-org/SDL)
- **字体**　[思源黑体 SC](https://github.com/adobe-fonts/source-han-sans)（Adobe）、[Roboto Condensed](https://github.com/googlefonts/roboto-3-classic)（The Roboto Project Authors）

---

本仓库用于发布 Better Radio。安装包不含游戏、运行器或音乐文件。播放需要联网，可听内容以网易云音乐账号的实际权限为准。
