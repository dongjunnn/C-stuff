/*-
 * Modernized single-thread MemoryPool (C++20).
 * - Keeps original API shape (allocate/deallocate/newElement/deleteElement).
 * - Uses std::byte + std::align for alignment.
 * - Uses std::construct_at / std::destroy_at.
 * - Stronger noexcept and attributes.
 *
 * NOTE: Thread-unsafe by design (no locks/atomics).
 */

#ifndef MEMORY_POOL_HPP
#define MEMORY_POOL_HPP

#include <cstddef>
#include <cstdint>
#include <new>
#include <type_traits>
#include <memory>      // construct_at / destroy_at
#include <utility>     // forward
#include <limits>      // numeric_limits
#include <cassert>

#ifndef MPOOL_DEBUG
#define MPOOL_DEBUG 0
#endif

#if MPOOL_DEBUG
#include <cstring>     // std::memset
#endif

template <typename T, std::size_t BlockSize = 4096>
class MemoryPool {
public:
  // --- standard allocator member types
  using value_type      = T;
  using pointer         = T*;
  using const_pointer   = const T*;
  using reference       = T&;
  using const_reference = const T&;
  using size_type       = std::size_t;
  using difference_type = std::ptrdiff_t;

  // C++20 allocator traits hints
  using propagate_on_container_copy_assignment = std::false_type;
  using propagate_on_container_move_assignment = std::true_type;
  using propagate_on_container_swap            = std::true_type;
  using is_always_equal                        = std::true_type;

  template <typename U>
  struct rebind { using other = MemoryPool<U, BlockSize>; };

  // --- ctors / dtors / assigns
  constexpr MemoryPool() noexcept;
  constexpr MemoryPool(const MemoryPool&) noexcept;
  constexpr MemoryPool(MemoryPool&& other) noexcept;
  template <class U>
  constexpr MemoryPool(const MemoryPool<U, BlockSize>&) noexcept;

  ~MemoryPool() noexcept;

  MemoryPool& operator=(const MemoryPool&)            = delete;
  MemoryPool& operator=(MemoryPool&& other) noexcept;

  // --- basic helpers
  [[nodiscard]] constexpr pointer       address(reference x)       const noexcept { return std::addressof(x); }
  [[nodiscard]] constexpr const_pointer address(const_reference x) const noexcept { return std::addressof(x); }

  // allocate/deallocate: one object at a time (n, hint ignored)
  [[nodiscard]] pointer allocate(size_type n = 1, const_pointer hint = nullptr);
  void                  deallocate(pointer p, size_type n = 1) noexcept;

  // allocator limits
  [[nodiscard]] constexpr size_type max_size() const noexcept {
    return std::numeric_limits<size_type>::max() / sizeof(value_type);
  }

  // placement construction helpers
  template <class U, class... Args>
  void construct(U* p, Args&&... args) {
    std::construct_at(p, std::forward<Args>(args)...);
  }
  template <class U>
  void destroy(U* p) {
    std::destroy_at(p);
  }

  // convenience wrappers
  template <class... Args> [[nodiscard]] pointer newElement(Args&&... args);
  void deleteElement(pointer p) noexcept;

  // equality per C++ allocators (stateless)
  friend constexpr bool operator==(const MemoryPool&, const MemoryPool&) noexcept { return true; }
  friend constexpr bool operator!=(const MemoryPool&, const MemoryPool&) noexcept { return false; }

private:
  // Internal node stored in free list; overlapped with T storage.
  union Slot_ {
    value_type element;
    Slot_*     next;
  };

  using slot_type_    = Slot_;
  using slot_pointer_ = Slot_*;

  // Current state
  slot_pointer_ currentBlock_; // head of block list
  slot_pointer_ currentSlot_;  // next free slot in current block
  slot_pointer_ lastSlot_;     // end sentinel of current block
  slot_pointer_ freeSlots_;    // freelist head (recycled slots)

  // Internal helpers
  [[nodiscard]] static constexpr std::size_t required_alignment() noexcept {
    // At least alignof(Slot_) so we can store pointer in free nodes
    return std::max<std::size_t>(alignof(Slot_), alignof(value_type));
  }

  // Acquire a new block and initialize currentSlot_/lastSlot_
  void allocateBlock();

  // Poison memory in debug builds to help catch UAF/double free
  static void debug_poison(void* p, std::size_t bytes) noexcept {
#if MPOOL_DEBUG
    std::memset(p, 0xDE, bytes);
#else
    (void)p; (void)bytes;
#endif
  }

  static void debug_clear(void* p, std::size_t bytes) noexcept {
#if MPOOL_DEBUG
    std::memset(p, 0xCD, bytes);
#else
    (void)p; (void)bytes;
#endif
  }

  static_assert(BlockSize >= 2 * sizeof(slot_type_), "BlockSize too small.");
};

#include "MemoryPool.ipp"

#endif // MEMORY_POOL_HPP
