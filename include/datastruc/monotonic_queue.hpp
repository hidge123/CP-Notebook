#pragma once

#include <cstddef>
#include <deque>
#include <utility>


template<typename T, typename IsOutdated, typename IsBetter>
class MonotonicQueue
{
private:
    std::deque<T> dq_;
    IsOutdated is_outdated_;
    IsBetter is_better_;

public:
    MonotonicQueue(void) = default;
    MonotonicQueue(IsOutdated is_outdated, IsBetter is_better):
        is_outdated_(std::move(is_outdated)),
        is_better_(std::move(is_better)) {}

    const T& front(void) const {return dq_.front();}
    std::size_t size(void) const {return dq_.size();}
    bool empty(void) const {return dq_.empty();}
    void clear(void) {dq_.clear();}

    void push(const T& item)
    {
        // remove outdated items
        while (!dq_.empty() && is_outdated_(item, dq_.front()))
            dq_.pop_front();
        
        // remove less items in tail
        while (!dq_.empty() && is_better_(item, dq_.back()))
            dq_.pop_back();
        
        // add new item
        dq_.push_back(item);
    }
};
