#ifndef RENDER_QUEUE_HPP
#define RENDER_QUEUE_HPP

#include <vector>

// its simply a proxy to a vector, for secure-ness and clarity
template <typename RequestType>
class RenderQueue {
  public:
    explicit RenderQueue(std::vector<RequestType>& buffer) : _buffer(buffer) {}

    void push(const RequestType& req)
    {
        _buffer.push_back(req);
    }

    void push(RequestType&& req)
    {
        _buffer.push_back(std::move(req));
    }

    template <typename... Args>
    void emplace(Args&&... args)
    {
        _buffer.emplace_back(std::forward<Args>(args)...);
    }

    void reserve(size_t n)
    {
        _buffer.reserve(n);
    }

  private:
    std::vector<RequestType>& _buffer; // NOLINT
};

#endif