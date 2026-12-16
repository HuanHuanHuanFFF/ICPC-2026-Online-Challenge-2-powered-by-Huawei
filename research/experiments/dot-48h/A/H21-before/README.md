# 研究归档恢复 · A 线 H21 起

仅用于本人私人项目。此说明和 RESTORE-A.py 是恢复材料，不是任务入口，不启动竞赛求解器。私有分支是可携带的精选文本与散列清单；**不是完整的云端原始证据包**。只要用 H14 主版本及紧预算生成器，先看 H14-after 的 A-lead/LOCAL-H14.md；不需要恢复全部实验。

## 链条与校验

- 基底是 H14-after 本地完整包。其 SHA256SUMS 的 SHA-256 必须是 `7120f8a8b01da568844e6177b5f104e4dc811663dea1ee5a82ff52837bdb54b8`。H14-before 不是增量基底，之前任一基底不能替换当前包。
- H21-before 开始，每次冻结的 PARENT.tsv 指向前一个冻结名和前包 SHA256SUMS 的 SHA-256。按同一顺序将所需各阶段**完整本地冻结目录**并排放置。每个阶段保持原名和原来的相对目录结构，不用增量包直接覆盖前一份；只需 H14-after 到目标，不需 H07。
- 四个研究组各有完整的 RESEARCH.sha256，列当时每个相对路径及其内容散列。完整基底有 research.tar.gz。增量的 delta.tar.gz 只装上一阶段不存在或内容已变的路径；MODES.tsv 列全量路径的普通文件权限 644/755；未出现在新索引的旧路径在本次视为已删除。文件改回旧值、同内容移到新路径、先删除后重建、仅变权限均可区分。没有中间二进制、仓库引用或外部链接依赖。脚本拒绝非普通成员，不从包里执行任何脚本。
- SOURCES.tsv 的路径相对于**恢复后的四组目录的共同父目录**，不保证它在当前私库精选里有独立副本。REMOTE.tsv 只列本次选中文本，ADDITIONS.tsv 是相对之前各次精选已变动的条目，两文件均非远程已上传凭证。实际远端状态取主控验证的提交号。

## 复建命令

在放置上述并排目录的文件夹中操作。以下以 H21-before 为例，将 STAGE 改为目标冻结名称，ROOT_HASH 改为从独立冻结回执核对的目标 SHA256SUMS 散列。使用可信的对应 RESTORE-A.py 和 GNU/Linux Python 3.12，先验 SHA256SUMS，再执行其中列出的恢复脚本。只核验时不创建恢复目录。

```sh
STAGE=H21-before
ROOT_HASH='替换为所选目标的64位小写散列'
(
  cd "$STAGE" &&
  printf '%s  SHA256SUMS\n' "$ROOT_HASH" | sha256sum -c - &&
  sha256sum -c --quiet SHA256SUMS
) && python3 "$STAGE/RESTORE-A.py" "$STAGE" --expected "$ROOT_HASH"
```

在同一工作目录、确认通过后，若需恢复，再执行以下命令，目标必须是冻结树以外、尚不存在的新目录。脚本不会覆盖在研目录。新目录需要容纳**全部未压缩数据**。

```sh
python3 "$STAGE/RESTORE-A.py" "$STAGE" --expected "$ROOT_HASH" --restore-new ../A-restored
```

脚本逐级核验父散列、整包索引、每个原始成员及最终路径来源。实际写入时每个最终文件仅从其最后一次内容变化处写入一次，并按目标权限设置，再从磁盘逐件重验。只有退出成功且目标里有 RESTORED.txt、没有 RESTORATION-INCOMPLETE.txt 时方可使用；中断时保留未完成目录，另选空路径，不要将其覆盖在活动目录上。恢复后的 A-blank、A-incumbent、A-lead、A-revival 应当是兄弟目录。需另行构建时再看各组说明，是否允许运行以用户最新要求为准。
