/*
 * SPDX-FileCopyrightText: Copyright The Zephyr Project Contributors
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef PORTABLE_KFIFO_H_
#define PORTABLE_KFIFO_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/*
 * 基于 Zephyr k_fifo 语义的可移植 C99 侵入式先进先出队列。
 * 无 Zephyr 依赖，不分配内存，不复制对象；入队和出队复杂度为 O(1)。
 * 接口独立，不直接兼容 Zephyr k_fifo 或 Linux 的字节型 kfifo。
 *
 * 适用条件：
 * - 传递消息结构体、数据块或任务描述符，由调用方提供节点存储。
 * - 裸机主循环轮询，或由上层 RTOS 配合信号量等机制通知消费者。
 * - 接受非阻塞操作：空队列立即返回 NULL，不提供超时等待和线程唤醒。
 * - 支持多生产者、多消费者，但所有并发访问必须由同一套锁保护。
 * - 不设置容量上限和队满反馈；容量由调用方可用的节点数量决定。
 *   需要固定容量、背压或限制积压时，应由上层管理节点池和配额。
 * - 按完整对象传递并保留消息边界；连续字节流通常应使用环形缓冲区。
 *
 * 将 struct kfifo_node 嵌入应用数据结构的第一个成员，便于直接转回对象指针：
 *     struct message { struct kfifo_node node; uint32_t value; };
 *     struct kfifo queue = KFIFO_INITIALIZER;
 *     struct message message = { { NULL }, 42U };
 *     kfifo_put(&queue, &message.node);
 *     struct message *received = (struct message *)kfifo_get(&queue);
 *
 * 节点由调用方管理，排队期间必须保持有效，出队后才能释放或再次入队。
 * 同一节点在出队前只能入队一次，不能同时属于多个队列。
 * 不检测重复入队和链表环；排队期间不得修改链接及消费者会访问的数据。
 * 队列对象和回调上下文必须在所有操作结束前保持有效。
 *
 * 两个回调都为 NULL 时，调用方必须保证所有访问串行执行，单生产者、
 * 单消费者场景也不能直接并发调用。并发时须同时提供 enter 和 leave，
 * 它们必须保护所有访问者并保证内存可见性。enter 返回保存的临界区状态，
 * leave 恢复该状态，例如进入临界区前的中断屏蔽状态。
 * 中断中使用时，回调必须适合中断上下文，不能使用可能阻塞的互斥锁。
 * 多核系统仅关闭本核中断不足以保护共享队列，须提供跨核同步。
 * 回调不得重入同一队列。初始化必须独占访问，不能遗弃仍在排队的节点。
 * 队列和节点参数不得为 NULL；接口不执行参数有效性检查。
 *
 * 查看队首、队尾和判空的结果仅代表检查时的状态。
 * 查看操作不转移节点所有权，解锁后也不保证节点仍有效；获取节点应使用 get。
 */
struct kfifo_node {
	struct kfifo_node *next;
};

typedef uintptr_t (*kfifo_enter_fn)(void *context);
typedef void (*kfifo_leave_fn)(void *context, uintptr_t key);

struct kfifo {
	struct kfifo_node *head;
	struct kfifo_node *tail;
	kfifo_enter_fn enter;
	kfifo_leave_fn leave;
	void *context;
};

#define KFIFO_INITIALIZER { NULL, NULL, NULL, NULL, NULL }

/**
 * @brief 初始化空队列；回调不成对时返回失败，队列保持原样。
 * @param fifo 待初始化的队列。
 * @param enter 进入临界区的回调；外部保证串行访问时可为 NULL。
 * @param leave 配对的退出临界区回调，或 NULL。
 * @param context 由调用方提供并维护的回调上下文。
 * @retval true 初始化成功。
 * @retval false 两个回调中仅一个为 NULL。
 */
bool kfifo_init(struct kfifo *fifo, kfifo_enter_fn enter,
		kfifo_leave_fn leave, void *context);

/**
 * @brief 将一个节点追加到队尾，耗时 O(1)，不分配内存。
 * @param fifo 已初始化的队列。
 * @param node 尚未入队的节点，其 next 字段会被覆盖。
 */
void kfifo_put(struct kfifo *fifo, struct kfifo_node *node);

/**
 * @brief 将调用方构造的链表整体追加到队尾，配置锁回调后受锁保护。
 * @param fifo 已初始化的队列。
 * @param head 非空、无环且尚未入队的链表首节点。
 * @param tail 从 head 可达的末节点，其 next 必须为 NULL。
 */
void kfifo_put_list(struct kfifo *fifo, struct kfifo_node *head,
		    struct kfifo_node *tail);

/**
 * @brief 立即取出最早入队的节点，并清空其 next 字段。
 * @param fifo 已初始化的队列。
 * @return 出队节点，所有权转交调用方；队列为空时返回 NULL。
 */
struct kfifo_node *kfifo_get(struct kfifo *fifo);

/**
 * @brief 查看队首节点，不将其出队。
 * @param fifo 已初始化的队列。
 * @return 队首节点，所有权仍属于队列；为空时返回 NULL。
 */
struct kfifo_node *kfifo_peek_head(struct kfifo *fifo);

/**
 * @brief 查看队尾节点，不将其出队。
 * @param fifo 已初始化的队列。
 * @return 队尾节点，所有权仍属于队列；为空时返回 NULL。
 */
struct kfifo_node *kfifo_peek_tail(struct kfifo *fifo);

/**
 * @brief 检查队列是否为空。
 * @param fifo 已初始化的队列。
 * @retval true 检查时队列为空。
 * @retval false 检查时队列至少包含一个节点。
 */
bool kfifo_is_empty(struct kfifo *fifo);

#ifdef __cplusplus
}
#endif

#endif /* 可移植 FIFO 头文件 */
