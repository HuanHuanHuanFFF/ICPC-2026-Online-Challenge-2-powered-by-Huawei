# 按问题检索 / Find a result

不知道比赛名、作者起的内部代号或提交编号，也可以从术语进入。默认索引只含当前数学、工程正文与独立短文，保留节标题及准确行号。打开命中后先确认假设、讨论的对象及证据类型，再引用结论。

| 你的问题 | 一条可以直接阅读的入口 |
|---|---|
| Posets, order polytope, chain polytope, 偏序面数 | [偏序与序多面体](../mathematics/poset-polytopes/README.md) |
| When can an invariant subspace lift to the integers? 整数提升 | [整数线性代数](../mathematics/integral-linear-algebra/README.md) |
| 单调校准、样本排序反转、baseline drift | [不可校准反例](../engineering/benchmarking/monotone-calibration-counterexample.md)、[消融归因](../engineering/benchmarking/ablation-baseline-drift.md) |
| Is a tiny score difference representable in binary64? 舍入单元 | [精确有理数见证](../engineering/numerical-reliability/rounding-cell-certificates.md) |
| 固定运行与现实截止时间、内存或结果有什么关系？ | [回放时钟](../engineering/performance-engineering/replay-clock-versus-wall-clock.md)、[静态大小与峰值内存](../engineering/performance-engineering/static-footprint-versus-peak-rss.md) |

## 命令行与机器读取

在仓库根运行（Python 3.9+ 标准库）：

```sh
python3 tools/find-research.py "10.1007/s00026-025-00776-9"
python3 tools/find-research.py "Bhandari Theorem 10"
python3 tools/find-research.py "order polytope"
python3 tools/find-research.py "acat(C120)"
python3 tools/test-search.py
python3 tools/find-research.py "舍入" --json --limit 5
python3 tools/find-research.py "baseline drift"
python3 tools/find-research.py "receipt-audit" --archive
python3 tools/find-research.py --check
```

直接读 [sections.tsv](sections.tsv) 可得到每个标题的相对路径、行号、主题、中英文检索线索、正文摘录、证据类别及该节直接证据链接与文献链接（相对原文章；为空时读文章的来源说明）；该 TSV 由 `python3 tools/find-research.py --build` 从正文再生成。引用时固定 Git revision、文件路径及具体节名，不能用文章级标签替代逐条检查。

仅在追历史原件时使用 [archive-documents.tsv](archive-documents.tsv) 或 `--archive`（按存档路径检索，不索引私有值或压缩包内文）。旧主题表的人工归类及原始章节仍在[归档索引](../archive/competition/knowledge/topics.md)和[旧章节表](../archive/competition/knowledge/sections.tsv)。

## Retrieval and citation

[Browse all documents](topics.md) · [Literature and scope](../notes/review.md) · [Eight-element counterexample](../notes/poset-facet-gap.md)

Run the commands above from a checkout. Search includes article and section titles, [curated bilingual terms](keywords.json), in-section links and the prose of the corresponding section. The TSV carries short previews. Rows without direct links inherit context only from the enclosing article. The evidence label is a navigation aid inferred from the heading. Verify each assertion at its source.

For a stable citation, record the authors, exact title, section, date, repository and full commit ID. On GitHub press **y** on the file to obtain a permanent link. A DOI in this index identifies the referenced paper. The independent notes have no assigned DOI.

**Example** · HuanF (HuanHuanHuanFFF) with AI agents, *An eight-element counterexample to the upper bound in Theorem 10 of Bhandari et al. (2025)*, 24 December 2026, `notes/poset-facet-gap.md`, at the revision consulted. Credit upstream works and consult the [reuse terms](../LICENSE.md).
