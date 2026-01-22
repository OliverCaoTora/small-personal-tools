#include <iostream>
#include <vector>
#include <numeric>

template <typename T>
class RingBuffer
{
private:
    std::vector<T> buffer_;
    std::size_t head_ = 0;
    std::size_t capacity_ = 0;
    std::size_t count_ = 0;

public:
    RingBuffer(size_t size_capacity) : buffer_(size_capacity), capacity_(size_capacity) {};

    void push_value(const T &value)
    {
        buffer_[head_] = value;
        head_ = (head_ + 1) % capacity_;
        if (count_ < capacity_)
        {
            count_++;
        }
    }

    size_t size() const
    {
        return count_;
    }

    T average() const
    {
        if (count_ == 0)
        {
            return T{};
        }
        T sum = std::accumulate(buffer_.begin(), buffer_.begin() + count_, T{});

        return sum / static_cast<T>(count_);
    }

    T operator[](size_t index) const
    {
        size_t tail = (head_ + capacity_ - count_) % capacity_;
        return buffer_[(tail + index) % capacity_];
    }

    void clear()
    {
        head_ = 0;
        count_ = 0;
    }
};
