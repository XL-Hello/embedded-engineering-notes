/*
 * SPDX-FileCopyrightText: Copyright The Zephyr Project Contributors
 * SPDX-License-Identifier: Apache-2.0
 */

#include "kfifo.h"

/* 保存进入临界区前的状态，由退出回调恢复。 */
static uintptr_t kfifo_lock(struct kfifo *fifo)
{
	if (fifo->enter != NULL) {
		return fifo->enter(fifo->context);
	}

	return 0U;
}

static void kfifo_unlock(struct kfifo *fifo, uintptr_t key)
{
	if (fifo->leave != NULL) {
		fifo->leave(fifo->context, key);
	}
}

bool kfifo_init(struct kfifo *fifo, kfifo_enter_fn enter,
		kfifo_leave_fn leave, void *context)
{
	/* 回调必须成对，避免临界区进入和退出不匹配。 */
	if ((enter == NULL) != (leave == NULL)) {
		return false;
	}

	fifo->head = NULL;
	fifo->tail = NULL;
	fifo->enter = enter;
	fifo->leave = leave;
	fifo->context = context;
	return true;
}

void kfifo_put_list(struct kfifo *fifo, struct kfifo_node *head,
		    struct kfifo_node *tail)
{
	uintptr_t key = kfifo_lock(fifo);

	/* 非空队列接到旧队尾；空队列同时建立队首。 */
	if (fifo->tail != NULL) {
		fifo->tail->next = head;
	} else {
		fifo->head = head;
	}
	fifo->tail = tail;
	kfifo_unlock(fifo, key);
}

void kfifo_put(struct kfifo *fifo, struct kfifo_node *node)
{
	/* 单节点按只有一个元素的链表追加。 */
	node->next = NULL;
	kfifo_put_list(fifo, node, node);
}

struct kfifo_node *kfifo_get(struct kfifo *fifo)
{
	uintptr_t key = kfifo_lock(fifo);
	struct kfifo_node *node = fifo->head;

	if (node != NULL) {
		fifo->head = node->next;
		/* 取走最后一个节点后，同时清空队尾。 */
		if (fifo->head == NULL) {
			fifo->tail = NULL;
		}
		/* 断开链接，节点所有权交回调用方。 */
		node->next = NULL;
	}
	kfifo_unlock(fifo, key);
	return node;
}

struct kfifo_node *kfifo_peek_head(struct kfifo *fifo)
{
	uintptr_t key = kfifo_lock(fifo);
	struct kfifo_node *node = fifo->head;

	kfifo_unlock(fifo, key);
	return node;
}

struct kfifo_node *kfifo_peek_tail(struct kfifo *fifo)
{
	uintptr_t key = kfifo_lock(fifo);
	struct kfifo_node *node = fifo->tail;

	kfifo_unlock(fifo, key);
	return node;
}

bool kfifo_is_empty(struct kfifo *fifo)
{
	return kfifo_peek_head(fifo) == NULL;
}
