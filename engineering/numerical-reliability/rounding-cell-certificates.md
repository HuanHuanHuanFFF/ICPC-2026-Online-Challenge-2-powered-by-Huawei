# 同一 binary64 不等于同一真值 / Certifying a rounding collision

两个固定表达式的真值严格不同，仍可能得到同一个 IEEE 754 binary64。比较打印串或重新算一次 double 不是独立证据。

[原有可运行见证](fixed-binary64-witness.py)只处理 AB 和 BA 两个确定的词。它用有理数分别构造指数值的上下界，再取候选 double 的左右相邻数，以精确有理数计算舍入单元的中点。两个界若严格落在同一单元内部，就证明了该值的最近舍入结果；两个候选的单元相同，而另一个精确整数差显示真值不等。不需用库的 exp 函数自证它的舍入行为。

```sh
python3 engineering/numerical-reliability/fixed-binary64-witness.py
```

程序只读取内置的两个样例并输出证书。它没有枚举所有输入，也没有证明平台任何指数实现都正确舍入。指定数制、舍入规则、是否含边界点以及想证明的是相等、顺序还是打印相同。[原件与出处](../../archive/competition/evidence/validation/relay-verification-20261220/original-math/identifiability/two_words_rounding.py)。

Keywords: IEEE 754, binary64, rounding cell, interval certificate, exact rational arithmetic, numerical reproducibility.
