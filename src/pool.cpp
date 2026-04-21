#include <cstdint>
#include <cstddef>
#include <new>
#include <cstring>
#include "./block.cpp"

constexpr std::size_t POOL_SIZE = 1 << 10;

class MemoryPool {
private:
    static std::byte pool[POOL_SIZE];
    static Block* head;
public:
    static void init() {
        head = new (pool) Block(POOL_SIZE- sizeof(Block));
    }

    static std::byte* get_pool() {
        return pool;
    }

    static Block* get_head() {
        return head;
    }

    static bool is_valid_ptr(void* ptr) {
        if(ptr == nullptr) return false;
        std::byte* byte_ptr = reinterpret_cast<std::byte*> (ptr);
        return byte_ptr >= pool && byte_ptr <= pool+POOL_SIZE;
    }

    static Block* get_free_block(){
        Block* current = head;
        while(!current->get_isfree()){
            current = current->get_next();
        }
        return current;
    }

    static void reset(){
        std::memset(pool, 0, POOL_SIZE);
        init();
    }

};