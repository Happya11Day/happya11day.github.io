---
title: 实现单链表与双向链表：从结点插入到销毁
date: 2026-12-15 00:00:00 +0800
categories: [数据结构, 线性表, 链表]
tags: [链表, 双向链表, 数据结构, 线性表]
description: 使用头文件和源文件实现带头结点的单链表与双向链表，逐步注释插入、删除、查找、求长和销毁操作。
toc: true
comments: false
---

链表通过结点之间的指针表示元素之间的先后关系，不需要把全部元素放在一段连续内存中。这篇笔记沿用[顺序表基础实现]({% post_url 2026-11-23-sequence-list-cpp %})的组织方式，用带头结点的单链表和双向链表完成常见的插入、删除、查找与销毁操作。

下面的代码按照四个文件组织：两个头文件声明结点类型和操作接口，两个源文件给出具体实现并补充注释。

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

| 模块 | 文件 | 主要内容 |
| --- | --- | --- |
| 单链表结构 | `Linklist.h` | `LNode` 结点、`Linklist` 头指针和操作声明 |
| 单链表实现 | `Linklist.cpp` | 初始化、插入、前插、删除、查找和求长度 |
| 双向链表结构 | `DLinklist.h` | 带 `prior`、`next` 两个指针的 `DNode` |
| 双向链表实现 | `DLinklist.cpp` | 初始化、后继插入、后继删除和整表销毁 |

## 一、单链表的结构与约定

单链表的每个结点只保存一个后继指针。带头结点的链表会在第一个数据结点之前放一个不保存有效数据的头结点，这样在第一个位置插入或删除时，不需要单独修改真正的首结点指针。

`Linklist` 表示指向头结点的指针类型。空表满足 `L->next == NULL`，第 `i` 个数据结点位于 `GetElem(L, i)` 返回的位置，位序 `i` 从 `1` 开始。按照当前实现，`GetElem(L, 0)` 返回头结点，负数位序返回 `NULL`。

## 二、单链表完整代码

### 1. 头文件 `Linklist.h`

```cpp
#pragma once

// 单链表结点只保存数据和下一个结点的地址。
typedef int Elemtype;
typedef struct LNode
{
	Elemtype data;          // 当前结点保存的元素
	struct LNode* next;     // 指向后继结点
}LNode, * Linklist;

// 单链表操作接口：类型和声明放在头文件，具体实现放在源文件。
bool InitList(Linklist& L);
bool ListInsert(Linklist& L, int i, Elemtype e);
bool InsertPriorNode(LNode* p, LNode* s);
bool ListDelete(Linklist& L, int i, Elemtype& e);
bool DeleteNode(LNode* p);
LNode* GetElem(Linklist L, int i);
LNode* LocateElem(Linklist L, Elemtype e);
int Length(Linklist L);
```

### 2. 源文件 `Linklist.cpp`

```cpp
#include <iostream>
#include "Linklist.h"

// 初始化带头结点的单链表。
bool InitList(Linklist& L)
{
	// 申请头结点；头结点不保存有效数据，只负责指向第一个数据结点。
	L = (LNode*)malloc(sizeof(LNode));
	L->next = NULL; // 空表中头结点的 next 为空
	return true;
}

// 在第 i 个位置插入元素 e，位序从 1 开始。
bool ListInsert(Linklist& L, int i, Elemtype e)
{
	if (i < 1)
		return false; // 位序小于 1 时不合法

	// 从头结点开始寻找第 i-1 个结点，p 最终作为新结点的前驱。
	LNode* p;
	int j = 0;
	p = L;
	while (p != NULL && j < i - 1)
	{
		p = p->next;
		j++;
	}
	if (p == NULL)
		return false; // 第 i-1 个结点不存在，插入位置越界

	// 创建新结点，并先让它接上原来的后继。
	LNode* s = (LNode*)malloc(sizeof(LNode));
	s->data = e;
	s->next = p->next;

	// 再让前驱结点指向新结点，完成插入。
	p->next = s;
	return true;
}

// 在结点 p 之前插入新结点 s。
// 调用时 p 应为普通数据结点，s 应为尚未加入链表的新结点。
bool InsertPriorNode(LNode* p, LNode* s)
{
	if (p == NULL || s == NULL)
	{
		return false;
	}

	// 先把 s 插到 p 的后面，再交换 p 与 s 保存的数据。
	// 交换后，逻辑顺序就变成 s 在 p 前面。
	s->next = p->next;
	p->next = s;
	Elemtype temp = p->data;
	p->data = s->data;
	s->data = temp;
	return true;
}

// 删除第 i 个结点，并通过 e 返回被删除的元素。
bool ListDelete(Linklist& L, int i, Elemtype& e)
{
	if (i < 1)
		return false; // 位序小于 1 时不合法

	// 找到第 i 个结点的前驱，即第 i-1 个结点。
	LNode* p;
	int j = 0;
	p = L;
	while (p != NULL && j < i - 1)
	{
		p = p->next;
		j++;
	}
	if (p == NULL)
		return false; // 前驱不存在，删除位置越界
	if (p->next == NULL)
		return false; // p 已经是最后一个结点，没有可删除的后继

	// q 指向真正要删除的结点，保存其数据后将它从链表中断开。
	LNode* q = p->next;
	e = q->data;
	p->next = q->next;
	free(q);
	return true;
}

// 直接删除指针 p 指向的结点。
bool DeleteNode(LNode* p)
{
	// 单链表没有指向前驱的指针，无法用 O(1) 方式删除尾结点。
	if (p == NULL || p->next == NULL)
		return false;

	// 把后继 q 的数据复制到 p，再删除 q。
	// 从逻辑上看，相当于删除了 p 原来保存的元素。
	LNode* q = p->next;
	p->data = q->data;
	p->next = q->next;
	free(q);
	return true;
}

// 按位序查找结点。i = 0 时返回头结点，i >= 1 时返回对应数据结点。
LNode* GetElem(Linklist L, int i)
{
	if (i < 0)
		return NULL;

	LNode* p = L;
	int j = 0;
	while (p != NULL && j < i)
	{
		p = p->next;
		j++;
	}

	return p;
}

// 按值查找第一个等于 e 的结点。
LNode* LocateElem(Linklist L, Elemtype e)
{
	// 头结点不参与按值查找，因此从第一个数据结点开始。
	LNode* p = L->next;
	while (p != NULL && p->data != e)
	{
		p = p->next;
	}
	return p;
}

// 统计单链表中数据结点的个数，不包含头结点。
int Length(Linklist L)
{
	int len = 0;
	LNode* p = L;
	while (p->next != NULL)
	{
		p = p->next;
		len++;
	}
	return len;
}
```

### 3. 单链表中的两个 O(1) 结点技巧

`InsertPriorNode` 和 `DeleteNode` 都利用了“交换或覆盖结点数据”的思路，但前提不同。

| 操作 | 核心步骤 | 使用前提 |
| --- | --- | --- |
| `InsertPriorNode(p, s)` | 先把 `s` 插到 `p` 后面，再交换两个结点的数据 | `p` 是普通数据结点，`s` 是未入链的新结点 |
| `DeleteNode(p)` | 把后继结点的数据复制到 `p`，再删除后继结点 | `p` 不是尾结点 |

`DeleteNode` 在 `p->next == NULL` 时返回 `false`。如果确实要删除尾结点，应由调用者使用按位序删除的 `ListDelete`，或者事先保存尾结点的前驱。

## 三、双向链表完整代码

双向链表的每个结点既保存后继指针 `next`，也保存前驱指针 `prior`。修改连接关系时，需要同时维护两个方向，顺序尤其重要。

### 1. 头文件 `DLinklist.h`

```cpp
#pragma once

// 双向链表结点：同时保存前驱和后继。
typedef int Elemtype;
typedef struct DNode
{
	Elemtype data;
	struct DNode* prior, * next;
}DNode, * DLinklist;

// 双向链表操作接口。
bool InitDLinklist(DLinklist& L);
bool InsertNextDNode(DNode* p, DNode* s);
bool DeleteNextDNode(DNode* p);
void DestroyList(DLinklist& L);
```

### 2. 源文件 `DLinklist.cpp`

```cpp
#include <iostream>
#include "DLinklist.h"

// 初始化带头结点的双向链表。
bool InitDLinklist(DLinklist& L)
{
	L = (DNode*)malloc(sizeof(DNode));
	if (L == NULL)
		return false; // 头结点申请失败

	// 初始时没有前驱也没有后继，两个方向的指针都置空。
	L->prior = NULL;
	L->next = NULL;
	return true;
}

// 在结点 p 之后插入新结点 s。
bool InsertNextDNode(DNode* p, DNode* s)
{
	if (p == NULL || s == NULL)
		return false;

	// 1. 让新结点接上 p 原来的后继。
	s->next = p->next;

	// 2. 如果原来存在后继，让它的 prior 改为指向新结点。
	if (p->next != NULL)
		p->next->prior = s;

	// 3. 补全新结点的前驱，并让 p 指向新结点。
	s->prior = p;
	p->next = s;
	return true;
}

// 删除结点 p 后面的一个结点。
bool DeleteNextDNode(DNode* p)
{
	if (p == NULL)
		return false;

	// q 是准备删除的后继结点。
	DNode* q = p->next;
	if (q == NULL)
		return false; // p 已经是最后一个结点

	// 先让 p 跳过 q；若 q 后面还有结点，再修正它的前驱指针。
	p->next = q->next;
	if (q->next != NULL)
		q->next->prior = p;
	free(q);
	return true;
}

// 销毁整个双向链表，包括头结点。
void DestroyList(DLinklist& L)
{
	// 反复删除头结点后的第一个数据结点，直到表中没有数据结点。
	while (L->next != NULL)
		DeleteNextDNode(L);

	// 数据结点全部释放后，再释放头结点并把头指针置空。
	free(L);
	L = NULL;
}
```

### 3. 双向链表指针修改顺序

以在 `p` 和原后继 `q` 之间插入 `s` 为例，插入前的关系是：

```text
p <-> q
```

插入后需要变成：

```text
p <-> s <-> q
```

代码先执行 `s->next = p->next`，此时还能通过 `p->next` 找到原来的 `q`，因此可以先把 `q->prior` 改成 `s`，再设置 `s->prior = p`，最后执行 `p->next = s`。如果过早把 `p->next` 改成 `s`，就会丢失原来后继结点的地址。

删除 `p` 的后继 `q` 时也要先判断 `q->next` 是否为空。若要删除的是尾结点，就不存在需要修改 `prior` 的后续结点，只需让 `p->next` 变成 `NULL`。

## 四、验证结果

把四个文件加入同一个项目后，使用独立测试程序依次验证单链表插入、前插、删除非尾结点、拒绝删除尾结点、按位序删除、查找与求长度，以及双向链表的后继插入、后继删除和整表销毁，得到以下结果：

```text
单链表(4): 10 20 30 40
单链表(5): 10 20 25 30 40
删除非尾结点: 成功
单链表(4): 10 25 30 40
删除尾结点: 拒绝
单链表(4): 10 25 30 40
按位序删除: 25
第 3 个元素: 40
查找 40 的位置: 找到
单链表(3): 10 30 40
双向链表: 50 100 200
正向指针关系: 1
双向链表: 100 200
双向链表: 100
销毁后头指针为空: 1
```

其中“正向指针关系: 1”表示测试时逐项检查了每个双向链表结点的 `prior` 和 `next`，所有连接关系一致；“1”表示判断成立。

## 五、复杂度与适用场景

| 操作 | 单链表 | 双向链表 | 说明 |
| --- | --- | --- | --- |
| 初始化 | O(1) | O(1) | 只创建头结点 |
| 按位序插入或删除 | O(n) | 已知前驱时 O(1) | 单链表通常需要从头寻找前驱 |
| 在给定结点前插入 | O(1) | 已知当前结点时 O(1) | 单链表通过交换数据实现 |
| 删除给定非尾结点 | O(1) | 已知当前结点时 O(1) | 单链表通过复制后继数据实现 |
| 按位序查找 | O(n) | O(n) | 链表不能像顺序表那样随机访问 |
| 按值查找 | O(n) | O(n) | 最坏需要遍历全部数据结点 |
| 求长度 | O(n) | O(n) | 需要沿指针逐个计数 |
| 销毁整表 | O(n) | O(n) | 每个结点只释放一次 |

除结点本身占用的空间外，上述操作只使用常数个辅助指针或变量，因此额外空间复杂度为 `O(1)`；保存 `n` 个元素本身需要 `O(n)` 的结点空间。单链表每个结点更省空间，双向链表多维护一个 `prior` 指针，但可以更方便地向前访问并删除给定结点。
