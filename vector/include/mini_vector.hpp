namespace mini {
    template<class T, class Alloc = std::allocator<T>>
    class vector {
    
    public:

    vector() noexcept(noexcept(Alloc())) = default;

    ~vector() {
        begin_ = nullptr; 
        end_ = nullptr; 
        cap_ = nullptr; 
        alloc_ = nullptr;
    }

    size_t size() const noexcept {
        return end_ - begin_;
    }

    bool empty() const noexcept {
        return end_ - begin_ == 0;
    }

    T* data() noexcept {
        return begin_;
    }

    const T* data() const noexcept {
        return begin_;
    }
    
    T& operator[](std::size_t i) noexcept


    private:
    T* begin_ = nullptr; 
    T* end_ = nullptr; 
    T* cap_ = nullptr; 
    Alloc alloc_ = nullptr;



    };

}