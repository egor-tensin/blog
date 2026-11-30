---
title: 'C++: std::make_shared'
category: C++
---
Speaking to myself: just put it in your head already, would you?

Without `std::make_shared`:

```
std::shared_ptr<T>(new T(args...))
```

performs at least two allocations: one for `T`, and one for the control block.
`std::make_shared` joins these two together, and only does one allocation.

Additionally (at least before C++17), a call like this:

```
f(std::shared_ptr<int>(new int(42)), g())
```

could cause a memory leak if `g()` throws due to how compiler were able to
interleave function calls.
`std::make_shared` eliminates this.

`std::make_unique` was also required for the issue above, and now, it's mostly
used for consistency, ease of refactoring and type safety reasons
(`std::make_unique` distinguishes between `T` & `T[]`; `std::unique_ptr` does
not).
