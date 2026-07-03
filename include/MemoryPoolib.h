/// @file MemoryPoolib.h
/// @brief 固定大小内存池的接口声明

#ifndef MEMORYPOOLIB_H_
#define MEMORYPOOLIB_H_
#include <vector>

/// @def MEMORYPOOLIB_API
/// @brief DLL 导入/导出标记
///
/// 构建 DLL 时定义为 __declspec(dllexport)，
/// 外部使用 DLL 时定义为 __declspec(dllimport)。
#ifdef MEMORYPOOLIB_EXPORTS
#define MEMORYPOOLIB_API __declspec(dllexport)
#else
#define MEMORYPOOLIB_API __declspec(dllimport)
#endif

/// @brief 将 n 向上对齐到 align 的整数倍
///
/// 原理：(n + align - 1) 先向上进位，再 & ~(align - 1) 把低位清零。
/// @param n     待对齐的值
/// @param align 对齐粒度（必须是 2 的幂）
/// @return 对齐后的值
static inline size_t
alignUp(size_t n, size_t align)
{
  return (n + (align - 1) & ~(align - 1));
}

/// @brief 固定大小内存块分配器
///
/// 每个 FixedSizePool 对象负责分配一种固定大小的内存块。
/// 内部维护一条空闲链表（m_freeList），链表节点复用空闲块的头部 sizeof(void*)
/// 字节。 当链表为空时，一次性 new 一页（多个块），把它们全部串入链表。
class MEMORYPOOLIB_API FixedSizePool
{
public:
  /// @brief 构造函数
  /// @param blockSize      每个块的大小（字节）
  /// @param blocksPerPage  每次 expand() 分配的块数，默认 1024
  explicit FixedSizePool(size_t blockSize, size_t blocksPerPage = 1024);

  /// @brief 析构函数，释放所有已分配的页
  virtual ~FixedSizePool();

  /// @brief 从空闲链表取一个块返回
  /// @return 分配到的内存块指针，链表为空时自动 expand
  void* allocate();

  /// @brief 把块归还到空闲链表头部
  /// @param p 要释放的指针
  void deallocate(void* p);

  /// @brief 获取每个内存块的大小
  /// @return 块大小（字节）
  size_t getBlockSize() const;

  /// @brief 获取每页包含的块数
  /// @return 块数
  size_t getBlocksPerPage() const;

private:
  /// @brief 确保 blockSize >= sizeof(void*)，因为空闲链表要用块前 sizeof(void*)
  /// 字节存 next
  /// @param s 原始大小
  /// @return 调整后的大小
  size_t adjustBlockSize(size_t s);

  /// @brief 分配一页，切成 m_blocksPerPage 个块，全部串入空闲链表
  void expand();

  /// @brief 空闲链表节点 —— 复用内存块自身的前 sizeof(void*) 字节
  struct m_Node
  {
    m_Node* next; ///< 指向下一个空闲块
  };

  m_Node* m_freeList;         ///< 空闲链表头指针（nullptr 表示空链表）
  size_t m_blockSize;         ///< 每个块的实际大小（已对齐）
  size_t m_blocksPerPage;     ///< 每页包含多少块
  std::vector<void*> m_pages; ///< 记录所有 new 出来的页首地址，供析构时释放
};

#endif // MEMORYPOOLIB_H_
