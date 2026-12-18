# 数据结构定稿回填检查

第 85–97 项采用用户确认的代码片段，算法文件与定稿逐字节一致。文件名、编号、封装形式及 SHA-256 见 `test/finalized_snippets.json`；`python test/finalized_snippets.py` 检查完整性。公共 C++17 环境在 `code/basic/contest_prelude.inc`，PDF 在数据结构章首展示一次。

原有接口速查表保持表格形式，接口变化同步更新表项。清单还记录本批原有四张接口表的行标识，完整性检查会核对表格与对应接口仍然存在。

- 第 85–87 项：全局 vector，按单翻译单元、单次复制检查。全局变量不是跨翻译单元的库接口。
- 第 88–97 项：独立 struct；Info、Tag 等必要类型嵌套在对应结构内。
- 这 13 个文件不加头文件、命名空间或保护宏；既有库头文件仍按原约定检查重复包含和多翻译单元链接。
- 各模板独立选择，同名 Seg 和全局变量不能在同一作用域重复复制。

## 运行

使用 Python 3.10+、GCC C++17；完整章节还需要 Boost.Multiprecision 头文件。通过 CXX 指定编译器，Boost 不在默认搜索路径时设置 CPLUS_INCLUDE_PATH。

```sh
python test/data_structure/run_tests.py
python test/check_examples.py data_structure
python test/notebook_sources.py
python test/check_manifest.py
python test/check_additions.py
CXX=clang++ python test/data_structure/check_confirmed.py --sanitize
```

`check_confirmed.py` 只运行本批 13 项的详细对拍与保留的原测试适配，共 26 个运行单元。原测试适配仅修改封装、下标、数值类型或测试骨架；更完整的独立暴力测试保存在同名主测试文件中。

`check_customizations.py` 从定稿即时生成测试副本，仅替换指定的 Info、Tag 或 merge/E，不维护第二份算法。三个测试分别核对仿射标记的先旧后新、字符串信息的左右顺序，以及数值仿射复合与非零单位元。副本和二进制仅写入系统临时目录。

## 本次验证

- GCC 16：44 份数据结构模板的基础环境与个人骨架编译检查；57 个章节运行单元与 3 个扩展性检查通过。
- PDF 代码复制检查：44 个数据结构示例通过；全局输入先设置，struct 实例与调用放在 solve 内。
- Clang ASan/UBSan：本批 26 个运行单元与 3 个扩展性检查通过。
- 增补模板检查：12 份源码、16 个运行单元与 12 个复制示例通过。
- 原始备份哈希、源码唯一展示和依赖链接检查通过；原算法稳定标签及排列顺序保持不变。

未运行全项目其他章节的完整回归。正式 PDF 由既有 GitHub Actions 工作流生成，不提交 PDF 或字体缓存到 Git。
