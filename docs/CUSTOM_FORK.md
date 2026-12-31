# Custom Fork 工程规范（Switchblade）

本仓库是 `anomalyco/switchblade` 的个人定制 fork（`origin` → `chrisjingxin/switchblade`，`upstream` → `anomalyco/switchblade`）。所有新增功能与同步操作遵循以下原则，目标是**低冲突开发、定期快速同步上游、重复功能退场、以正式 macOS App 形态长期使用**。

## 1. Fork 架构与低冲突开发原则

- **集中隔离**：所有定制逻辑优先放在独立目录或带 `custom_` / `custom-` 前缀的文件中（`src/custom/`、`libs/ui/mac/custom_*.h`、`scripts/custom-*.sh`、`docs/CUSTOM_FORK.md`）。
- **极薄上游钩子**：对上游已有文件的修改尽量控制在 1–5 行（只做转发/传参/字段声明），**避免**顺手重构、重排或格式化上游无关代码。
- **分支约定**：只在 `custom` 分支开发与提交，只推送到 `origin/custom`；**绝不**推送到 `dev` 或 `production`。

## 2. 上游优先与重复功能退场原则（Upstream-First）

由于上游 `anomalyco/switchblade` 迭代很快，同步或开发新功能时始终遵循：

- **上游已实现则优先用上游**：如果官方仓库新增了与我们定制重复的功能（例如官方中文 / i18n 本地化、官方彩色图标等），**直接采用官方实现**。
- **干净退场**：决定切换为官方实现后，删除 `src/custom/`（或 `libs/ui/mac/custom_*.h`）下对应的定制文件、上游薄钩子以及对应单测；仅在确有必要时保留一次性用户配置迁移逻辑。
- **开发前先查上游**：新增大功能前先 `git fetch upstream`，确认 `upstream/dev` 是否已有同类实现或正在演进的接口，避免重复造轮子。

## 3. 定期同步上游流程

上游仓库以 `dev` 为默认主干，官方 Release Tag（如 `v0.1.20`）直接打在 `upstream/dev` 上。

- **日常主力使用（推荐）**：优先同步到最新官方 Release Tag（如 `v0.1.20`），版本与官方发布 **1:1 严格对齐**。
- **尝鲜最新修复**：需要未发版的修复时，再同步 `upstream/dev`（版本号会自动带 `+dev.<sha>` 标记）。

建议定期按以下顺序同步：

```sh
# 1. 拉取上游分支与官方 Release Tag，先检查是否有与定制重复的新特性
git fetch upstream --tags
git tag -l 'v[0-9]*' --sort=-v:refname | head -n 5
git log --oneline HEAD..v0.1.20   # 替换成最新官方 Tag，或 upstream/dev

# 2. 合并上游代码（如有重复功能，优先保留上游实现并清理我方对应定制）
git merge v0.1.20                 # 或 git merge upstream/dev

# 3. 验证代码规范、死代码/Lint、关键单测、构建与动效审计
./scripts/style-lint.sh
./scripts/store.sh dead && ./scripts/store.sh lint
./scripts/test.sh src/custom/l10n_tests.blood
./scripts/test.sh src/custom/icon_tiles_tests.blood
./scripts/build.sh
./.build/Switchblade.app/Contents/MacOS/switchblade --demo --motion-trace

# 4. 确认无误后推送到自己的 fork（切勿推 dev/production）
git push origin custom

# 5. 更新本机常驻 App（会自动计算并注入定制版本号，见第 4、6 节）
./scripts/custom-install-app.sh
```

> 提示：若冲突集中在上游刚重构的视图文件，先看上游新结构，再把 `src/custom/*` 的 1–5 行钩子重新接回即可；不要强行保留过时的上游旧实现。

## 4. 版本号与上游对应规则

- **不修改上游 `VERSION` 文件**：仓库里的 `VERSION` 仅为占位默认值（`0.1.0`），官方真实版本号来自 Git Release Tag（如 `v0.1.20`）。保持 `VERSION` 不动可避免合并冲突。
- **自动计算格式**：`<上游Tag>-custom.<定制提交数>+<上游短SHA>`
  - 精确对齐官方 Tag 时：如 `0.1.20-custom.5+c965d63`
  - 超出官方 Tag、跟进 `upstream/dev` 时：如 `0.1.20-custom.5+dev.8576122`
- **自动注入且不脏工作区**：`./scripts/custom-install-app.sh` 自动通过 `SWITCHBLADE_VERSION` 注入 `Info.plist` 与 `src/build_info.blood`（通道保持 `local`），构建完成后通过 `trap` 自动还原 `src/build_info.blood`。可随时运行 `./scripts/custom-install-app.sh --print-version` 查看当前版本号。

### 版本与上游对应记录表

| 个人版本 | 日期 | 上游基准 | 主要变更 |
| --- | --- | --- | --- |
| `0.1.20-custom.5+c965d63` | 2026-12-30 | `v0.1.20` (`c965d63`) | 合并官方 `v0.1.20`；简体中文汉化 + 天气/城市本地化；Liquid Glass 多色分层图标；fork 规范与常驻安装脚本 |
| `0.1.22-custom.9+05a1258` | 2026-12-31 | `v0.1.22` (`05a1258`) | 合并官方 `v0.1.22`；接入上游应用本地化别名并保留定制应用显示名、拼音与中文搜索；Tab 补全、中文 UI 与彩色图标 |
| `0.1.24-custom.12+cdf2070` | 2026-12-31 | `v0.1.24` (`cdf2070`) | 合并官方 `v0.1.24`（7 标签嵌套设置、剪贴板 AES-256-GCM 加密、移至下方显示器、右键操作菜单、macOS 更锐利 Metal 文本渲染与文件拖出/可缩放相机）；更新中文汉化与多色图标色相；退场定制 drawable 1:1 投影改用上游实现 |

## 5. 当前定制功能清单

| 功能 | 主要隔离文件 | 上游薄钩子 / 变更点 | 上游替代后如何退场 |
| --- | --- | --- | --- |
| 简体中文汉化 + 中文搜索适配 + 天气/城市本地化 | `src/custom/l10n*.blood`、`src/custom/search_zh.blood`、`libs/switchblade_host/mac/custom_app_names_mac.h` | 设置页 `Language` 项、视图文本与命令本地化钩子；`emoji.blood`、`quicklinks.blood`、`search/results.blood`、`weather*.blood`、`gif_library.blood`、`sys_mac.m` 的中文搜索薄钩子；`sys_mac.m` 合并上游 `app_localized_mac.h` 的本地化别名与定制应用显示名/拼音钩子 | 上游提供官方 zh-CN / i18n 后，删除 `src/custom/l10n*.blood`、`src/custom/search_zh*.blood`、`custom_app_names_mac.h` 与对应钩子；仅保留上游 `app_localized_mac.h` 的功能 |
| Liquid Glass 多色分层图标 | `libs/ui/mac/custom_color_icons_mac.h`、`src/custom/icon_tiles*.blood` | `libs/ui/` 新增 `ICON_HIERARCHICAL` / `ICON_RICH_COLOR` 与 `metal_mac.m` 分支；`view_components`、`view_settings`、`view_modes`、`view_hyperkey`、`view_row_icons`、`view_widget_strip` 薄钩子 | 上游提供官方彩色/多色 Liquid Glass 图标后，移除对应渲染分支、`custom_color_icons_mac.h` 与 `src/custom/icon_tiles*.blood` |
| Fork 规范与常驻 App 安装脚本 | `docs/CUSTOM_FORK.md`、`scripts/custom-install-app.sh` | `AGENTS.md` 底部 `Fork Conventions` 短指针 | 长期保留 |
| Root 搜索框 Tab 补全顶部建议 | `src/custom/tab_complete.blood` | `app_chat.blood` 的 `RootTabTarget.Complete`、`input_keys.blood` 的 Tab 处理、`view.blood` 的底部提示 | 上游将行内幽灵补全接到 Tab 后删除 |
| Root 数字极简时间小组件 | `src/custom/clock_widget.blood`、`clock_widget_tests.blood` | `widgets.blood` 的 `WidgetKind.Clock` 与槽位/构建钩子、`view_widget_strip.blood` 文本路由、`widget_refresh.blood` 分钟刷新、三处激活路由 | 上游提供官方数字时钟 widget 后删除定制 Clock 分支与 `clock_widget*.blood` |
| 纯净原生 Liquid Glass 通道与高对比文字补偿 | `libs/ui/mac/custom_glass_mac.h`、`src/custom/native_glass_ink.blood` | `shell_mac.m` 保留连续圆角裁剪、切换 `Aqua`/`DarkAqua`、同步 `glass_view.frame`，并在 `blood_ui_set_visible` 显示时校验 `backingScaleFactor`（避免 1x/2x 切屏缩放滞后）；`metal_mac.m` 底稿关闭 CoreGraphics Font Smoothing，并在 1x 非 Retina 屏（`scale < 1.5`）启用整像素对齐（drawable 1:1 投影已由上游 `v0.1.24` 提供，定制版退场）；`libs/ui/mac/custom_glyph_mac.h` 在 1x 屏混回 30% 平滑（`CUSTOM_SMOOTH_MIX_1X`），并在实际窗口启动时从 `shaders.metal.inc` 拼出修正版 `glyph_fs`（透明底上用 sRGB 空间混色；无头渲染不变，上游 shader 与 metallib 不改，锚点失配时回退上游）；`view_draw.blood` 跳过 Metal 底板并传递 `RUN_ON_LIGHT`/`RUN_ON_DARK`；`palette.blood` / `custom_theme.blood` 适度增强 `Title`/`Text`/`Quiet`/`Faint` 对比度；`boot.blood` / `input_pointer.blood` 自动跟随深浅主题；“系统磨砂”（`glass_opacity`、`fill_alpha` 为 0 且 `backdrop_frost` > 0，仅自定义槽位可达；加白由 `native_tint` 自由调节。Blood 与 `custom_glass_style_mac.h` 两条下发路径都用 `Clear` 样式标记该模式）改用系统 `Popover` 材质并把色彩增强从 2 降到 1.4（`custom_apply_system_frost` / `custom_tune_system_frost`），模糊半径仍由 `backdrop_frost` 控制，文字沿用高对比墨色。当前选定值：`backdrop_frost` 0.964（半径 70）、`native_tint` 0.30（白）、`rim_alpha` 0.05 | 上游默认采用纯净原生 `NSGlassEffectView`、1x 屏整像素对齐与玻璃文字极性/对比度后删除 `custom_glass_mac.h`、`native_glass_ink.blood` 与薄钩子 |

## 6. macOS 正式常驻 App 安装与长期使用规范

定制版应作为**正式安装的 macOS App**（`/Applications/Switchblade.app`）长期使用，**不要**把 `./scripts/run.sh` 或 `./scripts/dev.sh` 当作日常启动方式。

每次同步上游或完成定制更新后，执行：

```sh
./scripts/custom-install-app.sh              # 构建、校验签名、覆盖安装到 /Applications/Switchblade.app 并启动
./scripts/custom-install-app.sh --no-build   # 已执行过 ./scripts/build.sh 时直接安装并启动
./scripts/custom-install-app.sh --no-launch  # 仅安装不立即启动
```

使用时的 3 个关键注意点：

1. **签名与 TCC 权限**：脚本使用 `./scripts/bootstrap.sh` 创建的持久化本地签名证书（`Switchblade Local Dev`，Bundle ID `com.anomaly.switchblade.dev`，channel `local`），且拒绝安装 ad-hoc 未签名包。**首次**从官方正式版（`anomaly.switchblade`）切换到定制版时，需要重新授予一次辅助功能、日历、通讯录、相机等系统权限；此后只要证书与 Bundle ID 不变，每次升级都会自动保留权限。
2. **关闭官方自动更新**：在「设置 → 更新」中保持**自动更新关闭**（构建通道保持 `local`），防止官方更新器把定制版 `/Applications/Switchblade.app` 覆盖回官方原版。后续升级统一走「同步上游 → `./scripts/custom-install-app.sh`」。
3. **开机自启**：安装到 `/Applications/Switchblade.app` 后，直接在应用内开启「设置 → 通用 → 登录时启动」，即可像普通 macOS App 一样长期常驻。
