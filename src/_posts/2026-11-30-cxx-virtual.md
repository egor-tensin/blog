---
title: 'C++: virtual methods'
category: C++
snippets_root_directory: snippets/cxx_virtual
snippets_language: c++
snippets:
  basic:
    - basic.cpp
  destructor_bad:
    - destructor_bad.cpp
  destructor_good:
    - destructor_good.cpp
---
It's been recently made very clear to me that I don't understand how virtual
methods work in C++, especially in regards to their interaction with
constructors & destructors.

Consider the following example:

{% include jekyll-theme/snippets/section.html section_id='basic' %}

What will this print?
I got stumped by this during a recent coding interview, unfortunately.

OK, it's obvious enough that all the calls between `Constructed` and `Exiting`
will print `B::f`.
This happens because each class gets a vtable, consisting of pointers to the
virtual method implementations for that class.
Each object of those classes gets a vptr at the beginning of that object in
memory, pointing to the corresponding vtable, so here it's all good and well.

But why is the implementation of `A::f` called in `A::A`?
It's fairly easy to explain: the derived implementation in `B::f` might use
some as-of-yet unconstructed data members, things like that, so access to the
derived implementation is forbidden.

Same goes for the destructors.
If access to the derived implementation was allowed, it could use some
already-destructed data, which is why it is also forbidden.

How does it work with indirect dispatch, though (`call_virtual_f` in the
example above)?
This method can be seen as implemented as something like this:

```
A::call_virtual_f:
    load vptr from this
    load f's address from vtable
    call f
```

Constructors & destructors update the vptr to point to the corresponding vtable
automatically.

### Virtual destructors

Virtual destructors are simple.
As a rule of thumb, a destructor should either be public & virtual or private.

Otherwise, code like that might incorrectly call the base class's destructor.

{% include jekyll-theme/snippets/section.html section_id='destructor_bad' %}

```
A
B
~A
```

Making the base class's destructor `virtual` fixes the problem:

{% include jekyll-theme/snippets/section.html section_id='destructor_good' %}

```
A
B
~B
~A
```
