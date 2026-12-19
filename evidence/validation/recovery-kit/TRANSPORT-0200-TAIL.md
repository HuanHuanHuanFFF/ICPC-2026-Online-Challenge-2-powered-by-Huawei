# 恢复包运输说明

原 5,306,466 字节归档以三个二进制分卷原样存放；从仓库根执行下列命令重组后，再按 [TAIL-0200.zh.md](TAIL-0200.zh.md) 核验和提取。各分卷不是独立压缩包。

```sh
sha256sum -c evidence/validation/recovery-kit/TRANSPORT-0200-TAIL.sha256
cat evidence/validation/recovery-kit/combined-source-and-evidence-0200-TAIL.tar.gz.part01 evidence/validation/recovery-kit/combined-source-and-evidence-0200-TAIL.tar.gz.part02 evidence/validation/recovery-kit/combined-source-and-evidence-0200-TAIL.tar.gz.part03 > evidence/validation/recovery-kit/combined-source-and-evidence-0200-TAIL.tar.gz
sha256sum -c evidence/validation/recovery-kit/REMOTE-PRIORITY-0200-TAIL.sha256
```
