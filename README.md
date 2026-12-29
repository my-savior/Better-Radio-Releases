# Better Radio

把你的网易云音乐歌单带进 GTA VI。上车，打开电台轮盘，选中 **Better Radio**，就能听自己的歌。它有独立的电台位置，原版电台照常保留。

**Windows x64**　｜　[Launcher VI 创意工坊](https://vi.ramirinko.top/workshop/)　·　[使用指南](docs/guide-2.0.md)　·　[适配版本](docs/compatibility.md)　·　[项目致谢](CREDITS.md)

[**2.x 管理器下载 · 2.0.12**](https://github.com/my-savior/Better-Radio-Releases/releases/tag/v2.0.12)　·　[1.x 保留版 · 1.2.13](https://github.com/my-savior/Better-Radio-Releases/releases/tag/v1.2.13)　·　[公开源码](source/README.zh-CN.md)　·　[Source & tests](source/README.md)

## 第一次使用

| 你在用什么 | 怎样安装 |
| --- | --- |
| [Launcher VI](https://vi.ramirinko.top/?lang=zh-CN) | 在 Windows 版启动器的「创意工坊」里搜索 **Better Radio · 网易云音乐电台**，选择游戏版本并安装。无需另装管理器。 |
| 独立管理器 | 在上方 2.x 发行页下载并打开 `Better-Radio.exe`，在「游戏环境」添加游戏文件夹，点击「安装电台」。 |

同一个游戏目录选一种安装方式即可。支持 **Vodka、Larp More Better（LMB）和 LarpCity**，具体版本见[兼容性列表](docs/compatibility.md)。

> [!IMPORTANT]
> **已安装 1.x 的玩家**请保留原安装和设置，等专用升级包发布后再迁移。请勿直接覆盖旧版或在同一目录叠装工坊版。[1.2.10 发行页](https://github.com/my-savior/Better-Radio-Releases/releases/tag/v1.2.10)和[旧版指南](https://github.com/my-savior/Better-Radio-Releases/blob/main/docs/Better-Radio-Guide.pdf)仅供旧版用户参考。

进入游戏，选中 **Better Radio**，按 **F3** 打开音乐面板。点左下角「登录」，用网易云音乐 App 扫码，在手机上确认。打开歌单，点一首歌就能播放。

## 2.0 的新变化

- **从扫码到点歌，全程留在游戏里。** 登录后，左下角变成「音乐库」。在这里可以搜索歌曲、浏览专辑、听每日推荐，也可以点击「词」查看同步歌词。
- **点歌后，歌单停在你刚才翻到的位置。** 底栏显示实际要播的下一首，开了随机播放也能看。想看完整顺序，点右下角的队列按钮。
- **下次上车，接着听上次那首。** 同一账号会记住播放队列、上次的歌曲、播放模式和音质偏好。重新进入游戏后，选中电台即可续播。
- **六款 HUD 可以搭配使用。** 比如让右上角的歌词常显，左侧封面只在手动切歌时出现 5 秒。每款都能单独调位置、大小和显示时机，重叠时点「帮我排开」。
- **安装更简单。** 2.0 改用原生音乐服务和 WPF 界面，省去了旧版 Electron 播放器的单独下载，也无需安装网易云音乐桌面客户端。

[设置手柄和快捷键](docs/guide-2.0.md#快捷键与手柄)　·　[搭配歌词与 HUD](docs/guide-2.0.md#歌词与-hud)　·　[常见问题](docs/guide-2.0.md#常见问题)

## 开源协作

模组作者可以查看 [VISE 启动逻辑](source/startup/order.rs)、[手机应用共存测试](source/tests/coexistence.py)和[原生轮盘测试](source/wheel/fixture.cpp)。这些测试使用模拟数据，无需安装游戏或登录音乐账号。

[AGPL-3.0-only](source/LICENSE) 适用于 `source/` 里的兼容代码和文档。这个目录只包含项目的一部分。各项来源与授权范围见[源码说明](source/NOTICE.md)。

For mod authors, see the [VISE compatibility notes](source/docs/vise.md), [offline tests](source/README.md) and [contribution guide](source/CONTRIBUTING.md).

## 致谢

感谢 **YunxiRamito** 提供的架构思路。

如果你常在不同游戏版本之间切换，推荐去看看 [Launcher VI 官网](https://vi.ramirinko.top/?lang=zh-CN)。可以在那里浏览社区仓库、对比玩家实测帧率，也可以逛逛[创意工坊](https://vi.ramirinko.top/workshop/)，发现更多 Mod、插件和主题。

感谢 [YetEaseMusic](https://github.com/Gloridust/YetEaseMusic) 提供音乐服务核心，感谢 [VISE](https://github.com/letilav0/VISE) 提供游戏界面接口。更多技术、设计和字体来源见[致谢与许可](CREDITS.md)。

---

作者 [wish_u_w](https://space.bilibili.com/20547040)　·　[问题反馈](https://github.com/my-savior/Better-Radio-Releases/issues)　·　[发行记录](https://github.com/my-savior/Better-Radio-Releases/releases)

安装包不含游戏、启动器或音乐文件。播放需要联网，可听曲目和音质取决于网易云音乐账号权限及曲目资源。
