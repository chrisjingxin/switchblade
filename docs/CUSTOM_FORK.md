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

建议定期（如每周或上游发布新版本时）按以下顺序同步：

```sh
# 1. 拉取上游并先检查是否有与定制功能重复的新特性
git fetch upstream
git log --oneline HEAD..upstream/dev

# 2. 合并上游最新代码（如有重复功能，优先保留上游实现并清理我方对应定制）
git merge upstream/dev

# 3. 验证代码规范、死代码/Lint、关键单测、构建与动效审计
./scripts/style-lint.sh
./scripts/store.sh dead && ./scripts/store.sh lint
./scripts/test.sh src/custom/l10n_tests.blood
./scripts/test.sh src/custom/icon_tiles_tests.blood
./scripts/build.sh
./.build/Switchblade.app/Contents/MacOS/switchblade --demo --motion-trace

# 4. 确认无误后推送到自己的 fork（切勿推 dev/production）
git push origin custom

# 5. 更新本机常驻 App（见第 5 节）
./scripts/custom-install-app.sh
```

> 提示：若冲突集中在上游刚重构的视图文件，先看上游新结构，再把 `src/custom/*` 的 1–5 行钩子重新接回即可；不要强行保留过时的上游旧实现。

## 4. 当前定制功能清单

| 功能 | 主要隔离文件 | 上游薄钩子 / 变更点 | 上游替代后如何退场 |
| --- | --- | --- | --- |
| 简体中文汉化 + 天气/城市本地化 | `src/custom/l10n*.blood` | 设置页 `Language` 项、视图文本与命令本地化钩子 | 上游提供官方 zh-CN / i18n 后，删除 `src/custom/l10n*.blood` 与对应钩子 |
| Liquid Glass 多色分层图标 | `libs/ui/mac/custom_color_icons_mac.h`、`src/custom/icon_tiles*.blood` | `libs/ui/` 新增 `ICON_HIERARCHICAL` / `ICON_RICH_COLOR` 与 `metal_mac.m` 分支；`view_components`、`view_settings`、`view_modes`、`view_hyperkey`、`view_row_icons`、`view_widget_strip` 薄钩子 | 上游提供官方彩色/多色 Liquid Glass 图标后，移除对应渲染分支、`custom_color_icons_mac.h` 与 `src/custom/icon_tiles*.blood` |
| Fork 规范与常驻 App 安装脚本 | `docs/CUSTOM_FORK.md`、`scripts/custom-install-app.sh` | `AGENTS.md` 底部 `Fork Conventions` 短指针 | 长期保留 |

## 5. macOS 正式常驻 App 安装与长期使用规范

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
