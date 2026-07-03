/// @file MemoryPoolib.cpp
/// @brief 固定大小内存池的实现

#include "MemoryPoolib.h"
#include <cstddef>

/// @brief 构造函数：保存参数，空闲链表初始为空
/// @param blockSize      每个块的大小（字节）
/// @param blocksPerPage  每页块数
FixedSizePool::FixedSizePool(size_t blockSize, size_t blocksPerPage)
  : m_blockSize{ adjustBlockSize(blockSize) }
  , m_blocksPerPage{ blocksPerPage } /* 保存每页块数 */
  , m_freeList{ nullptr } /* 空闲链表初始为空，首次 allocate 会触发 expand */
{
}

/// @brief 析构函数：遍历所有已分配的页，逐一用 operator delete[] 归还给堆
FixedSizePool::~FixedSizePool()
{
  /* 遍历 m_pages 中保存的每一页首地址 */
  for (void* p : m_pages) {
    ::operator delete[](p); /* 必须用 array delete 匹配 new[] */
  }
}

/// @brief 从空闲链表头取一个节点返回
/// @return 分配到的内存块指针；链表为空时先 expand 分配新页
void*
FixedSizePool::allocate()
{
  /* 如果空闲链表为空，先分配新页并构建链表 */
  if (!m_freeList) {
    expand();
  }
  /* 摘下链表头节点 */
  m_Node* head = m_freeList;
  m_freeList = head->next; /* 头指针后移 */
  return head;             /* 返回这块内存给调用方 */
}

/// @brief 把用户归还的内存块重新挂回空闲链表头部
/// @param p 待释放的指针
void
FixedSizePool::deallocate(void* p)
{
  /* 不允许释放空指针，直接返回 */
  if (!p) {
    return;
  }
  /* 把这块内存当作链表节点，头插法插回空闲链表 */
  m_Node* node = static_cast<m_Node*>(p);
  node->next = m_freeList; /* 新节点指向原链表头 */
  m_freeList = node;       /* 更新链表头 */
}

/// @brief 获取每个内存块的大小
/// @return 块大小（字节）
size_t
FixedSizePool::getBlockSize() const
{
  return m_blockSize;
}

/// @brief 获取每页包含的块数
/// @return 块数
size_t
FixedSizePool::getBlocksPerPage() const
{
  return m_blocksPerPage;
}

/// @brief 保证 blockSize 不小于 sizeof(void*)，并按 void* 对齐
///
/// 每个空闲块的前 sizeof(void*) 字节要用来存 next 指针。
/// @param s 原始大小
/// @return 调整后的大小
size_t
FixedSizePool::adjustBlockSize(size_t s)
{
  size_t ptrSize = sizeof(void*);
  return alignUp(s < ptrSize ? ptrSize : s, alignof(void*));
}

/// @brief 分配一页并切成块，全部串入空闲链表
///
/// 计算一页的总字节数后用全局 operator new[] 分配，
/// 切成 m_blocksPerPage 个块，从头插法依次加入空闲链表。
void
FixedSizePool::expand()
{
  /* 计算一页的总字节数 */
  size_t pageByte = m_blockSize * m_blocksPerPage;
  /* 用全局 operator new[] 分配一整页内存 */
  char* page = static_cast<char*>(::operator new[](pageByte));
  /* 把页首地址记下来，析构时释放用 */
  m_pages.push_back(page);

  /* 把这一页切成 m_blocksPerPage 个块，依次头插法串入空闲链表 */
  for (size_t i{ 0 }; i < m_blocksPerPage; ++i) {
    /* 计算第 i 个块的起始地址 */
    char* addr = page + i * m_blockSize;
    /* 把这个块当作链表节点，头插法加入空闲链表 */
    m_Node* n = reinterpret_cast<m_Node*>(addr);
    n->next = m_freeList;
    m_freeList = n;
  }
}
