# Better Radio 兼容性工具

[English](README.md) · [复现条件与边界](docs/interop.md) · [贡献指南](CONTRIBUTING.md) · [来源](NOTICE.md)

Better Radio 在离线单人游戏中加入独立电台，支持播放歌单和同步歌词。

**与 VISE 共存**

可直接查看 D2.3 试件使用的[启动判断源码](startup/order.rs)、[五项离线测试](startup/review.rs)和[运行说明](docs/vise.md)。这次在 Continued 工坊版与 VISE 1.2.1 同开时，电台和受测的手机应用可以共存。台标仍使用回退图标，轮盘末首显示有待验证。

本目录也提供 Better Radio 2.0.9 管理器的两段诊断源码，以及给模组作者复现手机图标与轮盘文字问题的离线例子。完整电台、音乐服务、游戏接入、素材和签发系统不在本目录内。

[2.x 管理器下载](https://github.com/my-savior/Better-Radio-Releases/releases/tag/v2.0.12) · [1.x 保留版](https://github.com/my-savior/Better-Radio-Releases/releases/latest) · [全部发行记录](https://github.com/my-savior/Better-Radio-Releases/releases)

## 怎么验证

只使用合成数据，无需游戏、真实日志、账号或网络。从仓库根目录执行一次 `cd source`，再按需运行下面的命令。

- 64 位环境使用 Rust 1.85 或以上版本，运行 `rustc --edition=2024 --test -D warnings startup/review.rs -o startup-check.exe`，再执行 `./startup-check.exe`。覆盖两种先后、停用、等待超时及最后一轮状态变化。
- 在有 Python 3.9 或更高版本的环境运行 `python -I -B tests/coexistence.py`。四项测试覆盖容量、后装顺序、快速切歌和同名内容撤销后重新出现。输入和预期结果见[模型](tests/coexistence.py)。
- 在 Windows x64 的 PowerShell 7 运行 `pwsh -NoProfile -File ./test.ps1`。脚本在内存中编译两段源码，预期通过 39 项检查。路径判断沿用管理器的 Windows 语义。
- [C11 与 C++20 轮盘样本](wheel/fixture.cpp)提供独立的读写两端。按[英文构建说明](README.md#optional-native-example)运行 CTest 会自动造图。两种策略各检查 840 种时序，比较立即交付与下一次绘制。只验证离线模型，没有接入 VISE。

## 如何解读

- [加载记录](src/LoaderEvidence45.cs)只处理调用方选定的一次启动区间。旧格式需要 `BetterRadio-GameAudio.dll` 的有效事件，单独出现 `BetterRadio-VI.dll` 不满足这个条件。`unknown` 表示证据不足。同局识别到两个模块，不能据此归因。
- [收听记录](src/ListenerEvidence45.cs)只在条件允许时比较前后两次采样的计数。送过图标、音频写入计数增长和人能听到声音是三件不同的事。
- PhoneKit 与 VISE 例子是独立模型。它们能展示问题和建议验证的行为，不能代替当前版本的游戏实测。

欢迎提供版本组合、复现顺序、启用前后对照和脱敏结果。请勿公开完整日志、个人目录、凭据或游戏文件。

`source/` 下的代码与文档按 [AGPL-3.0-only](LICENSE) 提供，署名 Better Radio contributors。上游项目及其他发行物各自保留原有条款。
