---
title: 链表应用题：经典算法整理
date: 2026-12-15 03:00:00 +0800
categories: [数据结构, 线性表, 链表]
tags: [链表, 双向链表, 数据结构, 算法题, 线性表]
description: 整理 20 道链表应用题的解题思路、满分答案、带注释代码、复杂度分析与考研真题图解。
toc: true
comments: false
---

这篇笔记收录链表的 20 道经典应用题，覆盖删除、逆置、拆分、合并、公共结点、循环链表、双指针与频度调整等问题。所有函数都建立在[链表基础实现]({% post_url 2026-12-15-linklist-cpp %})的类型和操作约定之上，第 12、14、15、16、18 题按照题设使用对应的链表结构。

> 文中代码严格保留上传的原作答逻辑、函数签名和语句顺序，只补充简体中文注释与排版；文字说明、复杂度分析及考研真题各小问按 408 阅卷要求补全。标记为“考研真题”的题目会在右侧目录中突出显示。

全文使用的基础类型如下。第 13 题还需要带频度域的 `Dnode13`，将在对应题目中单独给出。

```cpp
typedef int Elemtype;

typedef struct LNode
{
	Elemtype data;          // 数据域
	struct LNode* next;     // 指向后继结点
} LNode, * Linklist;

typedef struct DNode
{
	Elemtype data;
	struct DNode* prior;    // 指向前驱结点
	struct DNode* next;     // 指向后继结点
} DNode, * DLinklist;
```

<div class="article-tags">
  <span class="article-tags-label">标签：</span>
{% for tag in page.tags %}
  <a
    class="article-tag"
    href="{{ site.baseurl }}/tags/{{ tag | slugify | url_encode }}/"
    title="查看标签 {{ tag }} 的相关文章"
  >{{ tag }}</a>
{% endfor %}
</div>

## 内容概览

| 编号 | 题目 | 核心方法 | 时间复杂度 | 空间复杂度 | 备注 |
| --- | --- | --- | --- | --- | --- |
| 01 | 删除所有值为 x 的结点 | 前驱扫描、逐个释放 | O(n) | O(1) |  |
| 02 | 删除最小值结点 | 一次遍历维护最小值前驱 | O(n) | O(1) |  |
| 03 | 单链表就地逆置 | 头插法重建链表 | O(n) | O(1) |  |
| 04 | 删除指定值域内的结点 | 前驱扫描、范围筛选 | O(n) | O(1) |  |
| 05 | 两个单链表的公共结点 | 长度对齐、双指针 | O(m+n) | O(1) | 只写思想 |
| 06 | 拆分单链表为 A、B | 交替摘取、B 表头插 | O(n) | O(1) |  |
| 07 | 删除有序表中的重复元素 | 相邻比较、原地删除 | O(n) | O(1) |  |
| 08 | 由公共元素建立单链表 C | 有序归并、头插建表 | O(m+n) | O(m+n) | 不破坏 A、B |
| 09 | 求两个有序集合的交集 | 三指针、复用 A 结点 | O(m+n) | O(1) |  |
| 10 | 判断连续子序列 | 逐起点模式匹配 | O(mn) | O(1) |  |
| 11 | 判断循环双链表是否对称 | 首尾双指针相向移动 | O(n) | O(1) |  |
| 12 | 合并两个循环单链表 | 找到两表尾结点、重接 | O(m+n) | O(1) |  |
| 13 | 按访问频度调整的双链表查找 | 查找后向前调整位置 | O(n) | O(1) |  |
| 14 | 单链表循环右移 k 个位置 | 找新表头和新表尾 | O(n) | O(1) |  |
| 15 | 判断单链表是否存在环 | 快慢指针 | O(n) | O(1) |  |
| 16 | 求单链表的最大孪生和 | 找中点、后半段逆置、双指针 | O(n) | O(1) |  |
| 17 | 倒数第 k 个结点 | 快慢指针保持 k 个结点间距 | O(n) | O(1) | 考研真题 |
| 18 | 两个单词的共同后缀 | 长度对齐后同步比较地址 | O(m+n) | O(1) | 考研真题 |
| 19 | 删除绝对值重复的结点 | 辅助标记数组 | O(m+n) | O(n) | 考研真题 |
| 20 | 重排为交替首尾序列 | 找中点、逆置后半段、交替合并 | O(n) | O(1) | 考研真题 |

## 01. 删除所有值为 x 的结点

### 题目

在带头结点的单链表 `L` 中，删除所有值为 `x` 的结点，并释放其空间。假设值为 `x` 的结点不唯一，试编写算法实现上述操作。

### 思路

扫描时让 `p` 始终表示当前待检查结点的前驱。若 `p->next` 的值为 `x`，就令 `p->next` 跳过该结点并释放它；删除后不能让 `p` 后移，因为新的 `p->next` 仍可能是值为 `x` 的结点。只有当前结点的值不为 `x` 时，才把 `p` 移到下一个结点。

### 代码

```cpp
void Delx(Linklist& L, Elemtype x)
{
	LNode* p = L; // p 始终指向待检查结点的前驱

	while (p->next != NULL)
	{
		if (p->next->data != x)
		{
			p = p->next; // 当前结点保留，继续检查后继
		}
		else
		{
			LNode* temp = p->next; // 保存即将删除的结点
			p->next = temp->next;  // 前驱跳过待删结点
			free(temp);            // 释放结点空间

			// 此处不能让 p 后移：新的 p->next 仍可能等于 x
		}
	}
}
```

### 复杂度分析

每个结点最多比较一次、删除一次，时间复杂度为 `O(n)`；只使用常数额外指针，空间复杂度为 `O(1)`。

## 02. 删除最小值结点

### 题目

试编写在带头结点的单链表 `L` 中删除一个最小值结点的高效算法（假设该结点唯一）。

### 思路

用 `minpre` 保存最小值结点的前驱，初值为头结点。扫描过程中用 `p->next` 检查每个数据结点，发现更小的值时同时更新最小值及其前驱。扫描结束后，`minpre->next` 就是最小值结点，把它从链表中摘下并释放。

### 代码

```cpp
bool DelMin(Linklist& L)
{
	LNode* p = L;

	if (p->next == NULL)
		return false; // 空表不存在最小值结点

	Elemtype min = p->next->data; // 先以第一个数据结点为最小值
	LNode* minpre = p;            // minpre 是当前最小值结点的前驱

	while (p->next != NULL)
	{
		if (p->next->data < min)
		{
			min = p->next->data; // 更新最小值
			minpre = p;          // 同时记录其前驱
		}
		p = p->next; // 继续向后扫描
	}

	LNode* temp = minpre->next;   // temp 指向唯一的最小值结点
	minpre->next = temp->next;    // 前驱跳过最小值结点
	free(temp);                   // 释放最小值结点
	return true;
}
```

### 复杂度分析

链表只遍历一次，时间复杂度为 `O(n)`；只使用常数个辅助指针，空间复杂度为 `O(1)`。

## 03. 单链表就地逆置

### 题目

试编写算法将带头结点的单链表就地逆置，所谓“就地”是指辅助空间复杂度为 `O(1)`。

### 思路

先把头结点与原数据结点断开，使 `L` 成为空链表；再依次取出原链表中的结点，用头插法插到 `L` 之后。每个结点只修改一次后继指针，因此不需要额外结点空间。

### 代码

```cpp
void RevereseList(Linklist& L)
{
	LNode* p = L->next; // p 指向尚未处理的第一个原结点
	L->next = NULL;     // 先把头结点构造成空表
	LNode* q = p;

	while (p != NULL)
	{
		q = p->next;        // 先保存原后继，防止修改 p->next 后丢失
		p->next = L->next;  // 将 p 插到头结点之后
		L->next = p;
		p = q;              // 继续处理原来的下一个结点
	}
}
```

### 复杂度分析

原表每个结点都被摘下并头插一次，时间复杂度为 `O(n)`；只使用常数个辅助指针，空间复杂度为 `O(1)`。

## 04. 删除指定值域内的结点

### 题目

设在一个带表头结点的单链表中，所有结点的元素值无序，试编写一个函数，删除表中所有处于给定两个值（作为函数参数给出）之间的元素（若存在）。

### 思路

令 `p` 指向待检查结点的前驱。若 `p->next` 的值严格位于 `a` 与 `b` 之间，就删除 `p->next`，并保持 `p` 不动；否则 `p` 后移。原代码按开区间 `(a, b)` 处理，端点值不删除；空表直接返回 `false`，其余情况处理结束后返回 `true`。

### 代码

```cpp
bool DeleteBetwab(Linklist& L, Elemtype a, Elemtype b)
{
	LNode* p = L; // p 是当前检查结点的前驱

	if (p->next == NULL)
		return false; // 空表直接返回

	while (p->next != NULL)
	{
		if (a < p->next->data && p->next->data < b)
		{
			LNode* temp = p->next; // 保存待删结点
			p->next = temp->next;  // 将待删结点脱离链表
			free(temp);            // 释放其空间
			// 删除后 p 不后移，继续检查新的 p->next
		}
		else
		{
			p = p->next; // 当前结点不在开区间内，保留
		}
	}

	return true;
}
```

### 复杂度分析

每个结点最多访问一次，时间复杂度为 `O(n)`；只使用常数额外空间，空间复杂度为 `O(1)`。

## 05. 两个单链表的公共结点

### 题目

给定两个单链表，试分析找出两个链表的公共结点的思想（不用写代码）。

### 分析

两个单链表从第一个公共结点开始，后续所有结点必然完全相同。原因是每个结点只有一个 `next` 指针，一旦两条链在某个结点汇合，之后只能沿着同一条后继链前进。因此，公共部分呈现“Y”形，而不是“X”形。

最直接的方法是用 `p` 依次扫描第一个链表的每个结点，并对每个 `p` 用 `q` 从头扫描第二个链表，比较 `p` 与 `q` 是否为同一个结点。该方法需要 `O(mn)` 时间。

高效的满分思路是“长度对齐、同步前进”：

1. 分别求两个链表的长度 `m`、`n`，令 `diff = |m-n|`。
2. 让较长的链表指针先向后移动 `diff` 步，使两个指针到各自表尾的距离相等。
3. 两个指针同步向后移动，并比较它们是否指向同一个结点。第一次相等的位置就是公共结点的起始位置。
4. 若两个指针同时走到 `NULL` 仍未相遇，则两个链表不存在公共结点。

判断时必须比较结点地址 `p == q`，不能只比较 `p->data == q->data`，因为不同结点可以保存相同的值，却并不共享后继存储空间。

### 复杂度分析

求长度和同步扫描都只遍历链表常数次，时间复杂度为 `O(m+n)`；只使用常数个辅助指针，空间复杂度为 `O(1)`。

## 06. 拆分单链表为 A、B

### 题目

设 `C = {a1, b1, a2, b2, …, am, bm}` 为线性表，采用带头结点的单链表存放。设计一个就地算法将其拆分为两个线性表，使 `A = {a1, a2, …, am}`，`B = {bm, …, b2, b1}`。

### 思路

令 `p` 每次指向 `A` 中待处理的 `ai`，`p->next` 是 `bi`，`temp` 保存下一组的 `a_{i+1}`。把 `bi` 摘下后用头插法插入 `B`，于是先被摘下的 `b1` 最终位于表尾，后摘下的结点依次靠近表头，正好得到 `B = {bm, …, b1}`。

### 代码

```cpp
Linklist Discreate(Linklist& A)
{
	Linklist B = (Linklist)malloc(sizeof(LNode)); // 为 B 申请头结点
	B->next = NULL;

	LNode* p = A->next; // p 指向当前组的 ai
	LNode* q = B;       // q 始终指向 B 的头结点
	LNode* temp;

	while (p != NULL)
	{
		temp = p->next->next;     // 保存下一组的第一个结点
		p->next->next = q->next;  // 把当前组的 bi 头插到 B 中
		q->next = p->next;

		p->next = temp;           // A 中只保留 ai
		p = temp;
	}

	return B;
}
```

### 复杂度分析

原表 `2m` 个结点各处理一次，时间复杂度为 `O(n)`，其中 `n = 2m`；只新申请一个头结点，辅助空间复杂度为 `O(1)`。

## 07. 删除有序表中的重复元素

### 题目

在一个递增有序的单链表中，存在重复的元素。设计算法删除重复的元素。例如 `(7, 10, 10, 21, 30, 42, 42, 42, 51, 70)` 将变为 `(7, 10, 21, 30, 42, 51, 70)`。

### 思路

有序链表中相等的元素一定相邻。令 `p` 指向当前保留的最后一个结点，`q = p->next` 是待比较结点。若二者值相等，就删除 `q`，并让 `p` 不动，继续检查新的 `p->next`；若不相等，才把 `p` 后移。

### 代码

```cpp
void DeleteSame(Linklist& L)
{
	LNode* p, * q;

	if (L->next == NULL)
		return; // 空表无需处理

	p = L->next; // p 指向最后一个已确认不重复的结点

	while (p->next != NULL)
	{
		q = p->next;
		if (p->data == q->data)
		{
			p->next = q->next; // 删除重复的后继结点
			free(q);
		}
		else
		{
			p = p->next; // 出现新值，保留 q 并继续向后
		}
	}
}
```

### 复杂度分析

每个结点最多比较一次、删除一次，时间复杂度为 `O(n)`；只使用常数个辅助指针，空间复杂度为 `O(1)`。

## 08. 由公共元素建立单链表 C

### 题目

设 `A` 和 `B` 是两个单链表（带头结点），其中元素递增有序。设计一个算法从 `A` 和 `B` 中的公共元素产生单链表 `C`，要求不破坏 `A`、`B` 的结点。

### 思路

利用两个有序表进行归并式比较：较小值对应的指针后移；两值相等时，为 `C` 新建一个结点，并采用原代码的头插法插入 `C` 中。由于不移动也不释放 `A`、`B` 的结点，原链表保持不变；按原作答方式，`C` 中公共元素的先后顺序与匹配顺序相反。

### 代码

```cpp
Linklist CreateSame(Linklist& A, Linklist& B)
{
	Linklist C = (Linklist)malloc(sizeof(LNode)); // C 的头结点
	C->next = NULL;

	if (A->next == NULL || B->next == NULL)
		return C; // 任一链表为空时，公共元素表为空

	LNode* p = A->next; // 只读扫描 A
	LNode* q = B->next; // 只读扫描 B

	while (p != NULL && q != NULL)
	{
		if (p->data < q->data)
			p = p->next; // A 当前值较小，不可能与 B 后续值相等
		else if (p->data > q->data)
			q = q->next; // B 当前值较小，A 后续值可能与之相等
		else
		{
			LNode* temp = (LNode*)malloc(sizeof(LNode));
			temp->data = q->data; // 复制公共值，不借用 A、B 的结点
			temp->next = C->next; // 头插到 C 中
			C->next = temp;
			q = q->next;
			p = p->next;
		}
	}

	return C;
}
```

### 复杂度分析

指针 `p`、`q` 合计最多前进 `m+n` 次，时间复杂度为 `O(m+n)`。`C` 最多包含 `min(m, n)` 个新结点，除结果表外只使用常数个辅助指针；把结果表计入空间时，空间复杂度为 `O(m+n)`。

## 09. 求两个有序集合的交集

### 题目

已知两个链表 `A` 和 `B` 分别表示两个集合，其元素递增排列。编制函数，求 `A` 与 `B` 的交集，并存放在 `A` 链表中。

### 思路

用 `p`、`q` 分别扫描 `A`、`B`，用 `r` 指向结果表 `A` 中最后一个已保留结点。若 `p` 的值较小，它不可能在有序表 `B` 的后续部分出现，释放 `p`；若 `p` 的值较大，只让 `q` 后移；若相等，把 `p` 接到 `r` 后面并同时推进。扫描结束后释放 `p` 剩余结点，并令 `r->next = NULL` 截断结果表。

### 代码

```cpp
Linklist FindSame(Linklist& A, Linklist& B)
{
	LNode* temp;

	if (A->next == NULL || B->next == NULL)
	{
		// 任一集合为空，交集为空；释放 A 中原有的全部数据结点
		while (A->next != NULL)
		{
			temp = A->next;
			A->next = A->next->next;
			free(temp);
		}
		return A;
	}

	LNode* p = A->next; // 扫描 A
	LNode* q = B->next; // 扫描 B
	LNode* r = A;       // r 指向结果表 A 的最后一个结点

	while (p != NULL && q != NULL)
	{
		if (p->data < q->data)
		{
			temp = p;       // p 小于 B 当前值，不可能属于交集
			p = p->next;
			free(temp);
		}
		else if (p->data > q->data)
		{
			q = q->next;    // 让 B 追赶 A 当前值
		}
		else
		{
			r->next = p;    // p 属于交集，保留在 A 中
			r = p;
			p = p->next;
			q = q->next;    // 两个集合递增，同时后移
		}
	}

	while (p != NULL)
	{
		temp = p;           // 剩余结点均不可能属于交集
		p = p->next;
		free(temp);
	}

	r->next = NULL;         // 结果表末尾置空，切断所有已删除结点
	return A;
}
```

### 复杂度分析

`p` 和 `q` 各自只向后移动，时间复杂度为 `O(m+n)`；结果复用 `A` 中结点，只使用常数个辅助指针，空间复杂度为 `O(1)`。

## 10. 判断连续子序列

### 题目

两个整数序列 `A = a1, a2, …, am` 和 `B = b1, b2, …, bn` 已经存入两个单链表中，设计一个算法，判断序列 `B` 是否是序列 `A` 的连续子序列。

### 思路

原作答直接把传入的 `A`、`B` 作为比较起点。对每个候选起点，用两个指针同步比较；一旦某位置不相等，就把 `A` 的起点后移一位，`B` 重新从原起点比较。若某一轮中 `B` 的指针走到 `NULL`，说明完整匹配；若 `A` 的所有起点都尝试完仍未匹配，则返回 `false`。

### 代码

```cpp
bool Pattern(Linklist A, Linklist B)
{
	if (B == NULL)
		return true;
	if (A == NULL)
		return false;

	LNode* p = A;     // p 扫描 A 的候选匹配段
	LNode* q = B;     // q 扫描 B
	LNode* start = p; // 记录本轮在 A 中的起点

	while (p != NULL && q != NULL)
	{
		if (p->data != q->data)
		{
			p = start->next; // 本轮失配，A 的起点后移一位
			start = p;
			q = B;           // B 重新从头比较
		}
		else
		{
			p = p->next;
			q = q->next;
		}
	}

	if (q == NULL)
		return true;
	else
		return false;
}
```

### 复杂度分析

最坏情况下 `A` 有 `O(m)` 个起点，每个起点最多比较 `O(n)` 个元素，时间复杂度为 `O(mn)`；只使用几个辅助指针，空间复杂度为 `O(1)`。若改用字符串匹配算法，可进一步优化到 `O(m+n)`，但本题最常考的满分实现是上述朴素匹配。

## 11. 判断循环双链表是否对称

### 题目

设计一个算法用于判断带头结点的循环双链表是否对称。

### 思路

令 `p = L->next` 从第一个数据结点向后移动，`q = L->prior` 从最后一个数据结点向前移动。每次比较 `p->data` 与 `q->data`，相等则向中间收缩。当两个指针相遇，或二者相邻且数据相等时，说明所有对称位置均相等。空表也视为对称。

### 代码

```cpp
bool Symmetry(DLinklist L)
{
	if (L->next == L)
		return true;

	DNode* p = L->next;  // p 从第一个数据结点向后移动
	DNode* q = L->prior; // q 从最后一个数据结点向前移动

	while (p != q && p->next != q)
	{
		if (p->data == q->data)
		{
			p = p->next;
			q = q->prior;
			if (p == q)
				return true;
		}
		else
			return false;
	}

	if (p == q || p->data == q->data)
		return true;
	else
		return false;
}
```

### 复杂度分析

每轮同时从两端向中间移动，最多比较一半结点，时间复杂度为 `O(n)`；只使用两个辅助指针，空间复杂度为 `O(1)`。

## 12. 合并两个循环单链表

### 题目

有两个循环单链表，链表头指针分别为 `h1`、`h2`。编写一个函数将链表 `h2` 链接到链表 `h1` 之后，要求链接后的链表仍保持循环链表形式。

### 思路

本题的 `h1`、`h2` 分别指向各自表中的第一个数据结点，不另设头结点。分别找到两个循环链表的尾结点 `p`、`q`：尾结点的后继等于 `h1` 或 `h2`。先令 `p->next = h2`，把第二张表接到第一张表之后；再令 `q->next = h1`，闭合为一张循环链表，最后返回 `h1`。

### 代码

```cpp
Linklist Link(Linklist& A, Linklist& B)
{
	LNode* p, * q;
	p = A; // p 用于寻找 A 的尾结点
	q = B; // q 用于寻找 B 的尾结点

	while (p->next != A)
		p = p->next; // 找到 A 的尾结点

	while (q->next != B)
		q = q->next; // 找到 B 的尾结点

	p->next = B; // A 的尾部接到 B 的第一个结点
	q->next = A; // B 的尾部回指 A，仍保持循环

	return A;
}
```

### 复杂度分析

两个链表各自从头遍历到尾，时间复杂度为 `O(m+n)`；只使用两个辅助指针，空间复杂度为 `O(1)`。

## 13. 按访问频度调整的双链表查找

### 题目

设有一个带头结点的非循环双链表 `L`，每个结点包含 `pre`、`data`、`next` 和访问频度 `freq`，初值均为零。每次进行 `Locate(L, x)` 时，令值为 `x` 的结点 `freq` 增 1，并使链表保持按访问频度递减的顺序排列；最近访问的结点排在频度相同的结点之前。编写 `Locate(L, x)`，返回找到结点的地址。

### 思路

先沿 `next` 查找值为 `x` 的结点；找不到返回 `NULL`。找到后令 `p->freq++`，再把 `p` 向前移动：只要 `p` 的前驱不是头结点，且前驱的频度小于等于 `p` 的频度，就把 `p` 摘下来插到前驱之前。循环结束时，`p` 已处在所有频度小于它的结点之前，也处在所有同频结点之前，符合“频度递减、同频最近访问在前”的要求。

### 代码

```cpp
typedef struct Dnode13
{
	Elemtype data;
	struct Dnode13* pre, * next; // 前驱和后继指针
	Elemtype freq = 0;           // 访问频度，初始化为 0
}Dnode13, * DLinklist13;

Dnode13* Locate(DLinklist13& L, Elemtype x)
{
	Dnode13* p = L;
	Dnode13* q;
	Dnode13* temp;

	while (p != NULL)
	{
		if (p->next == NULL)
		{
			return NULL; // 已到表尾仍未找到
		}
		else if (p->next->data != x)
			p = p->next;
		else
		{
			p->next->freq++; // 找到目标结点，频度加 1
			q = p->next;
			break;
		}
	}

	// 当前结点频度不小于前驱时，向前交换位置
	while (q->pre != L && q->freq >= q->pre->freq)
	{
		if (q->next != NULL)
		{
			temp = q->pre->pre;
			q->pre->next = q->next;
			q->next->pre = q->pre;
			q->next = q->pre;
			q->pre = q->pre->pre;
			temp->next->pre = q;
			temp->next = q;
		}
		else
		{
			temp = q->pre->pre;
			q->pre->next = q->next;
			q->next = q->pre;
			q->pre = q->pre->pre;
			temp->next->pre = q;
			temp->next = q;
		}
	}

	return q; // 返回找到并调整后的结点地址
}
```

### 复杂度分析

查找需要 `O(n)` 时间，向前移动的总次数最多为 `O(n)`，所以时间复杂度为 `O(n)`；只修改原有指针，空间复杂度为 `O(1)`。

## 14. 循环右移 k 个位置

### 题目

设将 `n`（`n > 1`）个整数存放到不带头结点的单链表 `L` 中，设计算法将 `L` 中保存的序列循环右移 `k`（`0 < k < n`）个位置。例如，若 `k = 1`，则将链表 `{0, 1, 2, 3}` 变为 `{3, 0, 1, 2}`。

要求：

1. 给出算法的基本设计思想。
2. 根据设计思想，用代码描述算法，关键之处给出注释。
3. 说明你所设计算法的时间复杂度和空间复杂度。

### 1）算法的基本设计思想

循环右移 `k` 个位置后，原链表的最后一个结点应连接到原链表的第一个结点，形成临时环；原链表的第 `n-k` 个结点应当成为新表尾，它的后继是第 `n-k+1` 个结点，也就是新表头。因此只需找到原表尾和新表尾，修改两个指针即可。

### 2）算法实现

```cpp
Linklist Converse(Linklist& L, int k)
{
	int n = 1;
	LNode* p = L;
	LNode* q = L;

	// 1. 统计结点个数，并让 p 指向原表尾
	while (p->next != NULL)
	{
		p = p->next;
		n++;
	}

	// 2. 找到新表尾：原表中第 n-k 个结点
	for (int i = 1; i <= n - k - 1; i++)
	{
		q = q->next;
	}

	// 3. 原尾接到原头，断开新表尾与后继，得到右移后的链表
	p->next = L;    // 临时首尾相接
	L = q->next;    // q 的原后继成为新表头
	q->next = NULL; // 新表尾后继置空

	return L;
}
```

### 3）复杂度分析

寻找原表尾和新表尾各遍历一次链表，时间复杂度为 `O(n)`；只使用常数个辅助指针，空间复杂度为 `O(1)`。

## 15. 判断单链表是否存在环

### 题目

单链表有环，是指单链表的最后一个结点的指针指向了链表中的某个结点。试编写算法判断单链表是否存在环。

要求：

1. 给出算法的基本设计思想。
2. 根据设计思想，用代码描述算法，关键之处给出注释。
3. 说明你所设计算法的时间复杂度和空间复杂度。

### 1）算法的基本设计思想

采用 Floyd 快慢指针法。慢指针每次向后走一步，快指针每次向后走两步。若链表无环，快指针一定先到达 `NULL`；若链表有环，快指针进入环后会不断绕圈，最终从后面追上慢指针，两者指向同一结点。因此，快慢指针相遇当且仅当链表有环。

### 2）算法实现

```cpp
bool FindLoop(Linklist& L)
{
	LNode* fast = L; // 每次移动两步
	LNode* slow = L; // 每次移动一步

	while (fast != NULL && fast->next != NULL)
	{
		fast = fast->next->next; // 快指针走两步
		slow = slow->next;       // 慢指针走一步

		if (fast == slow)
			return true; // 快指针追上慢指针，说明存在环
	}

	return false; // 快指针走到链尾，说明无环
}
```

### 3）复杂度分析

快指针每次移动两步，最多遍历整个链表一次，时间复杂度为 `O(n)`；只使用两个辅助指针，空间复杂度为 `O(1)`。

## 16. 单链表的最大孪生和

### 题目

设有一个长度 `n`（`n` 为偶数）的不带头结点的单链表，且结点值都大于 0。设计算法求这个单链表的最大孪生和。孪生和定义为一个结点值与其孪生结点值之和，对于第 `i` 个结点（从 0 开始），其孪生结点为第 `n-i-1` 个结点。

要求：

1. 给出算法的基本设计思想。
2. 根据设计思想，用代码描述算法，关键之处给出注释。
3. 说明你设计的算法的时间复杂度和空间复杂度。

### 1）基本设计思想

先用快慢指针找到前半段的最后一个结点：慢指针每次走一步，快指针每次走两步。偶数个结点时，慢指针正好停在左中点。把后半段从慢指针后断开，并原地逆置；此时两个指针分别从原表头和逆置后的后半段表头同步前进，每一对结点恰好互为孪生结点。累加每一对的值并维护最大值即可。

### 2）算法实现

```cpp
int TwinSum(Linklist L)
{
	int n = 1;
	LNode* p = L;
	while (p->next != NULL)
	{
		p = p->next;
		n++;
	}

	LNode* fast = L->next;
	LNode* slow = L;
	LNode* temp;

	// 快慢指针定位前半段的最后一个结点
	while (fast->next != NULL)
	{
		fast = fast->next->next;
		slow = slow->next;
	}

	LNode* newhead = NULL;
	LNode* q = slow->next;
	while (q != NULL)
	{
		temp = q->next;
		q->next = newhead; // 将后半段头插入逆置表
		newhead = q;
		q = temp;
	}

	int sum = 0;
	for (int i = 0; i < (n / 2); i++)
	{
		if (sum < L->data + newhead->data)
			sum = L->data + newhead->data;
		L = L->next;
		newhead = newhead->next;
	}

	return sum;
}
```

### 3）复杂度分析

定位中点、逆置后半段和计算最大孪生和各遍历一次，时间复杂度为 `O(n)`；所有操作都在原链表结点上完成，空间复杂度为 `O(1)`。

算法会原地改变后半段顺序；若题目要求最终恢复原链表，只需在计算结束后把后半段再逆置一次并接回，时间与空间复杂度不变。

## 17. <span class="exam-badge">考研真题</span> 2009 倒数第 k 个结点

### 题目

【2009 统考真题】已知一个带有表头结点的单链表，结点结构为 `[data | link]`。假设该链表只给出了头指针 `list`。在不改变链表的前提下，请设计一个尽可能高效的算法，查找链表中倒数第 `k` 个位置上的结点（`k` 为正整数）。若查找成功，算法输出该结点的 `data` 域的值，并返回 `1`；否则，只返回 `0`。

要求：

1. 描述算法的基本设计思想。
2. 描述算法的详细实现步骤。
3. 根据设计思想和实现步骤，采用程序设计语言描述算法，关键之处请给出简要注释。

### 1）基本设计思想

使用相距 `k` 个位置的两个快慢指针。令 `fast` 与 `slow` 都从头指针 `list` 出发，先让 `fast` 向前走 `k` 步；若链表长度不足 `k`，执行过程中或走完后会出现 `fast == NULL`，此时返回 `0`。否则让 `fast` 与 `slow` 同步前进，直到 `fast` 为 `NULL`，此时 `slow` 指向倒数第 `k` 个结点。

### 2）详细实现步骤

1. 令 `fast = slow = list`。
2. 用循环让 `fast` 前进 `k` 步；若执行中 `fast` 已为 `NULL`，返回 `0`。
3. 走完 `k` 步后若 `fast == NULL`，说明表长小于 `k`，返回 `0`。
4. 在 `fast != NULL` 时，`fast` 和 `slow` 同时后移一步；循环结束时 `slow` 指向倒数第 `k` 个结点。
5. 输出 `slow->data` 并返回 `1`。

### 3）代码与注释

```cpp
int FindKData(Linklist L, int k)
{
	LNode* fast = L; // 快指针
	LNode* slow = L; // 慢指针

	// fast 先向前走 k 步
	for (int i = 1; i <= k; i++)
	{
		if (fast != NULL)
		{
			fast = fast->next;
		}
		else
			return 0;
	}

	if (fast == NULL)
		return 0;

	// 两者同步前进；fast 到空时，slow 恰好位于倒数第 k 个结点
	while (fast != NULL)
	{
		fast = fast->next;
		slow = slow->next;
	}

	printf("%d", slow->data); // 输出找到结点的数据域
	return 1;
}
```

### 复杂度分析

快慢指针合计只遍历链表一次，时间复杂度为 `O(n)`；只使用两个辅助指针，空间复杂度为 `O(1)`。当 `k` 等于表长时，`fast` 走完 `k` 步指向表尾，随后同步循环使 `slow` 到达第一个数据结点，算法能够正确返回。

## 18. <span class="exam-badge">考研真题</span> 2012 两个单词的共同后缀

### 题目

【2012 统考真题】假定采用带头结点的单链表保存单词，当两个单词有相同的后缀时，可共享相同的后缀存储空间，例如 `loading` 和 `being` 的存储映像如下图所示。

<figure class="topic-diagram">
  <svg viewBox="0 0 900 300" role="img" aria-labelledby="suffix-word-title suffix-word-desc">
    <title id="suffix-word-title">两个单词共享后缀的链表示意图</title>
    <desc id="suffix-word-desc">str1 保存 loading，str2 保存 being，两条链表在字符 i 所在结点 p 处汇合，并共同使用 i、n、g 三个后缀结点。</desc>
    <defs>
      <marker id="suffix-arrow" markerWidth="8" markerHeight="8" refX="7" refY="4" orient="auto">
        <path d="M0,0 L8,4 L0,8 Z" fill="currentColor"></path>
      </marker>
    </defs>
    <g fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round">
      <rect x="34" y="48" width="72" height="40" rx="6"></rect>
      <rect x="142" y="48" width="64" height="40" rx="6"></rect>
      <rect x="242" y="48" width="64" height="40" rx="6"></rect>
      <rect x="342" y="48" width="64" height="40" rx="6"></rect>
      <rect x="442" y="48" width="64" height="40" rx="6"></rect>
      <rect x="542" y="48" width="64" height="40" rx="6"></rect>
      <rect x="642" y="48" width="64" height="40" rx="6"></rect>
      <rect x="742" y="48" width="64" height="40" rx="6"></rect>
      <rect x="34" y="190" width="72" height="40" rx="6"></rect>
      <rect x="152" y="190" width="64" height="40" rx="6"></rect>
      <rect x="262" y="190" width="64" height="40" rx="6"></rect>
      <path d="M106 68 H142 M206 68 H242 M306 68 H342 M406 68 H442 M506 68 H542 M606 68 H642 M706 68 H742 M806 68 H852" marker-end="url(#suffix-arrow)"></path>
      <path d="M106 210 H152 M216 210 H262 M326 210 H400 V112 H542" marker-end="url(#suffix-arrow)"></path>
      <path d="M574 160 V94" marker-end="url(#suffix-arrow)"></path>
    </g>
    <g fill="currentColor" font-size="17" text-anchor="middle">
      <text x="70" y="33">str1 头结点</text>
      <text x="70" y="74">head</text>
      <text x="174" y="74">l</text>
      <text x="274" y="74">o</text>
      <text x="374" y="74">a</text>
      <text x="474" y="74">d</text>
      <text x="574" y="74">i</text>
      <text x="674" y="74">n</text>
      <text x="774" y="74">g</text>
      <text x="70" y="176">str2 头结点</text>
      <text x="70" y="216">head</text>
      <text x="184" y="216">b</text>
      <text x="294" y="216">e</text>
      <text x="574" y="184" font-weight="700">p</text>
      <text x="670" y="166" font-size="14">共同后缀</text>
    </g>
  </svg>
  <figcaption>图：str1 的 loading 与 str2 的 being 在字符 i 所在结点 p 处共享后续存储空间。</figcaption>
</figure>

设 `str1` 和 `str2` 分别指向两个单词所在单链表的头结点，链表结点结构为 `[data | next]`。请设计一个时间上尽可能高效的算法，找出由 `str1` 和 `str2` 所指向两个链表共同后缀的起始位置，即图中的结点 `p`。

要求：

1. 给出算法的基本设计思想。
2. 根据设计思想，用代码描述算法，关键之处给出注释。
3. 说明你所设计算法的时间复杂度。

### 1）基本设计思想

公共后缀的长度相同，因此两个链表从公共后缀起点到表尾的结点数相等。先分别求出两个链表的长度，令较长链表的指针先走长度差 `diff` 步，使两个指针到表尾的距离相等；然后两个指针同步向后移动，比较它们是否为同一结点。第一次相等的位置就是共同后缀的起始结点；若同时走到 `NULL`，则不存在共同后缀。

### 2）代码与注释

```cpp
int len(Linklist& L)
{
	LNode* p = L;
	int n = 1;

	while (p->next != NULL)
	{
		p = p->next;
		n++;
	}

	return n;
}

LNode* FindNode(Linklist& str1, Linklist& str2)
{
	int len1 = len(str1);
	int len2 = len(str2);
	int k = (len1 > len2) ? (len1 - len2) : (len2 - len1);
	LNode* fast;
	LNode* slow;

	if (len1 > len2)
	{
		fast = str1;
		slow = str2;
		for (int i = 0; i < k; i++)
		{
			fast = fast->next;
		}
	}
	else
	{
		fast = str2;
		slow = str1;
		for (int i = 0; i < k; i++)
		{
			fast = fast->next;
		}
	}

	// 同步前进，比较结点地址而不是 data 值
	while (slow != fast)
	{
		fast = fast->next;
		slow = slow->next;
	}

	LNode* p = fast;
	return p;
}
```

### 3）时间复杂度

求两个链表长度共需 `O(m+n)`，对齐后同步扫描至多 `O(min(m,n))`，总时间复杂度为 `O(m+n)`；只使用常数个辅助指针，空间复杂度为 `O(1)`。

## 19. <span class="exam-badge">考研真题</span> 2015 删除绝对值重复的结点

### 题目

【2015 统考真题】用单链表保存 `m` 个整数，结点的结构为 `[data][link]`，且 `|data| ≤ n`（`n` 为正整数）。要求设计一个时间上尽可能高效的算法，对于链表中 `data` 的绝对值相等的结点，仅保留第一次出现的结点而删除其余绝对值相等的结点。

<figure class="topic-diagram">
  <svg viewBox="0 0 900 310" role="img" aria-labelledby="abs-delete-title abs-delete-desc">
    <title id="abs-delete-title">删除绝对值重复结点前后的单链表示意图</title>
    <desc id="abs-delete-desc">删除前 head 指向 21、-15、-15、-7、15；删除后保留第一次出现的 21、-15 和 -7，删除后面的 -15 与 15。</desc>
    <defs>
      <marker id="abs-arrow" markerWidth="8" markerHeight="8" refX="7" refY="4" orient="auto">
        <path d="M0,0 L8,4 L0,8 Z" fill="currentColor"></path>
      </marker>
    </defs>
    <g fill="none" stroke="currentColor" stroke-width="2" stroke-linecap="round">
      <rect x="40" y="46" width="62" height="42" rx="6"></rect>
      <rect x="148" y="46" width="62" height="42" rx="6"></rect>
      <rect x="256" y="46" width="62" height="42" rx="6"></rect>
      <rect x="364" y="46" width="62" height="42" rx="6"></rect>
      <rect x="472" y="46" width="62" height="42" rx="6"></rect>
      <rect x="580" y="46" width="62" height="42" rx="6"></rect>
      <path d="M102 67 H148 M210 67 H256 M318 67 H364 M426 67 H472 M534 67 H580 M642 67 H704" marker-end="url(#abs-arrow)"></path>
      <rect x="40" y="210" width="62" height="42" rx="6"></rect>
      <rect x="148" y="210" width="62" height="42" rx="6"></rect>
      <rect x="256" y="210" width="62" height="42" rx="6"></rect>
      <rect x="364" y="210" width="62" height="42" rx="6"></rect>
      <path d="M102 231 H148 M210 231 H256 M318 231 H364 M426 231 H486" marker-end="url(#abs-arrow)"></path>
      <path d="M256 132 L364 172 M364 132 L256 172" stroke-width="2.5"></path>
      <path d="M472 132 L580 172 M580 132 L472 172" stroke-width="2.5"></path>
    </g>
    <g fill="currentColor" font-size="17" text-anchor="middle">
      <text x="235" y="30">删除前</text>
      <text x="71" y="73">head</text>
      <text x="179" y="73">21</text>
      <text x="287" y="73">-15</text>
      <text x="395" y="73">-15</text>
      <text x="503" y="73">-7</text>
      <text x="611" y="73">15</text>
      <text x="704" y="73">∧</text>
      <text x="275" y="193">删除后</text>
      <text x="71" y="237">head</text>
      <text x="179" y="237">21</text>
      <text x="287" y="237">-15</text>
      <text x="395" y="237">-7</text>
      <text x="486" y="237">∧</text>
    </g>
  </svg>
  <figcaption>图：删除前为 21、-15、-15、-7、15；后两个绝对值重复的结点被删除后，结果为 21、-15、-7。</figcaption>
</figure>

要求：

1. 给出算法的基本设计思想。
2. 给出单链表结点的数据类型定义。
3. 根据设计思想，用代码描述算法，关键之处给出注释。
4. 说明你所设计算法的时间复杂度和空间复杂度。

### 1）基本设计思想

由于 `|data| ≤ n`，可申请长度为 `n+1` 的辅助标记数组，初始值全为 0。从头到尾扫描链表，对每个结点求其绝对值 `k`：若 `seen[k] == 0`，说明该绝对值第一次出现，保留结点并把 `seen[k]` 置为 1；否则删除该结点并释放空间。删除时让 `p` 保持为当前结点的前驱，删除后不后移。

### 2）结点类型定义

```cpp
typedef struct node
{
	int data;             // 结点保存的整数
	struct node* next;    // 指向后继结点
} NODE, * LinkList;
```

### 3）算法代码

下面继续沿用前文的 `LNode`、`Linklist` 类型，其字段与题目要求的 `NODE` 完全一致。

```cpp
void DeleteAbs(Linklist& L, int n)
{
	LNode* p = L; // p 始终指向当前结点的前驱
	LNode* q = L;
	int m;

	// array[k] 标记绝对值 k 是否已经出现过
	int* array = (int*)malloc(sizeof(int) * (n + 1));
	for (int i = 0; i < n + 1; i++)
	{
		array[i] = 0;
	}

	while (p->next != NULL)
	{
		m = p->next->data > 0 ? p->next->data : -p->next->data;
		if (array[m] == 0)
		{
			array[m] = 1;
			p = p->next; // 第一次出现，保留结点
		}
		else
		{
			q = p->next; // 绝对值重复，删除后继结点
			p->next = q->next;
			free(q);
		}
	}

	free(array); // 释放辅助标记数组
}
```

### 4）复杂度分析

扫描链表的时间为 `O(m)`，初始化标记数组的时间为 `O(n)`，因此严格总时间复杂度为 `O(m+n)`；在 `m` 与 `n` 同阶或只计链表遍历时通常简记为 `O(m)`。辅助数组需要 `n+1` 个整型空间，空间复杂度为 `O(n)`。

## 20. <span class="exam-badge">考研真题</span> 2019 重排单链表

### 题目

【2019 统考真题】设线性表 `L = (a1, a2, a3, …, a(n-2), a(n-1), a(n))` 采用带头结点的单链表保存，链表结点结构为：

```cpp
typedef struct node
{
	int data;
	struct node* next;
} NODE;
```

请设计一个空间复杂度为 `O(1)` 且时间上尽可能高效的算法，重新排列 `L` 中的各结点，得到线性表 `L′ = (a1, a(n), a2, a(n-1), a3, a(n-2), …)`。

要求：

1. 给出算法的基本设计思想。
2. 根据设计思想，用代码描述算法，关键之处给出注释。
3. 说明你所设计算法的时间复杂度。

### 1）基本设计思想

分成三步完成：

1. 用快慢指针找到中间位置。
2. 把后半段原地逆置，使后半段顺序反转。
3. 按原作答的循环方式，令 `h` 从前半段第一个结点出发，把逆置后的后半段结点依次插入前半段结点之间。

整个过程只修改原有结点的后继指针，不申请新结点，满足 `O(1)` 空间。

### 2）代码与注释

```cpp
Linklist Change(Linklist& L)
{
	LNode* fast = L; // 快指针
	LNode* slow = L; // 慢指针

	// 1. 快慢指针找到前半段的最后一个结点
	while (fast != NULL && fast->next != NULL)
	{
		fast = fast->next->next;
		slow = slow->next;
	}

	// 2. 将后半段原地逆置
	LNode* newhead = NULL;
	LNode* temp;
	LNode* q = slow->next; // q 指向后半段第一个结点

	while (q != NULL)
	{
		temp = q->next;
		q->next = newhead; // 头插到逆置半表
		newhead = q;
		q = temp;
	}

	slow->next = NULL; // 前半段末尾截断
	LNode* h = L->next;

	// 3. 按原作答方式交替合并两段
	while (newhead != NULL)
	{
		temp = h->next;
		h->next = newhead;
		h = temp;
		temp = newhead->next;
		newhead->next = h;
		newhead = temp;
	}

	return L;
}
```

### 3）时间复杂度

寻找中点、逆置后半段和交替合并各遍历链表一次，时间复杂度为 `O(n)`；除常数个辅助指针外不占用额外空间，空间复杂度为 `O(1)`。
