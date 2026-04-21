#include <cstdint>
#include <cstddef>

class Block
{
private:
    std::size_t size;
    bool is_free;
    uint32_t guard;
    Block *next;
public:
    static constexpr std::size_t GUARD_VALUE = 0xDEADBEEF;
    Block(int sz, bool is_free = true) : size(sz), is_free(is_free), guard(GUARD_VALUE) {}
    bool get_isfree(){
        return is_free;
    }
    size_t get_size(){
        return size;
    }
    uint32_t get_guard(){
        return guard;
    }
    Block* get_next(){
        return next;
    }
};

std::byte *get_data_ptr(Block *block)
{
    return reinterpret_cast<std::byte *>(block) + sizeof(Block);
}

Block *get_block_from_data_ptr(std::byte *data_ptr)
{
    return reinterpret_cast<Block *>(data_ptr - sizeof(Block));
}

bool is_block_valid(Block *block)
{
    return block->get_guard() == Block::GUARD_VALUE;
}