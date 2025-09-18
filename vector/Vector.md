
#### why overload const and non-const func
In C++, member functions can be overloaded based on whether the object they are called on is const or not. This is why containers like std::vector (and our own mini::vector) provide two versions of operator[].

When the vector itself is non-const, the overload returning T& is selected. This allows modification of the element, e.g. v[0] = 42;.

When the vector is const, the overload marked with const at the end of its signature is selected. This one returns const T&, ensuring you can only read the element, e.g. int x = cv[0]; but not modify it.

The const qualifier after the function name applies to the implicit this pointer, meaning the function promises not to modify the container’s state. This distinction is crucial: without the const overload, you wouldn’t be able to use operator[] on a const vector at all; without the non-const version, you wouldn’t be able to assign through operator[].

This const/non-const overload pattern is the standard approach in C++ for accessor functions such as front(), back(), data(), and operator[]. It provides safe, read-only access when the object is const, while still allowing full mutability when the object is non-const.


#### what is the point of the inner const in func