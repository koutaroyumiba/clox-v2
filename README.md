# SECOND RUN THROUGH OF CRAFTING INTERPRETERS

## Challenges

In the book, there's a bunch of 'extra for experts' type challenges that we can implement for our compiler. I skipped these when I did this the first time (mostly because I didn't know what I was doing) but now, I should be able to do it.

### 1. Devise an encoding that compresses the line information for a series of instructions on the same line

- change `writeChunk()` to write this compressed form
- implement a `getLine()` function that, given the index of an instruction, determines the line where the instruction occurs

We can run length encode the line numbers as we know that the write is monotonically increasing.

e.g.
```
instruction numbers:    0 1 2 3 4 5 6
line numbers:           1 1 1 2 2 2 2

line 1 contains 3 instructions {line:1, count:3}
line 2 contains 4 instructions {line:2, count:4}
```

So we can just save this information in a struct. When we write, we check the previous element of this info. If it is the same line, we add one to the count. If not, we add a new entry.

To get the line number for an instruction given its index, we can sequentially add the count of each line, returning the first line where we go over the index.

### 2. Implement a `OP_CONSTANT_LONG` that stores the operand as 24-bit number


### 3. Implement `reallocate` without calling `realloc()`, `malloc()` or `free()`. You are allowed to call `malloc()` once at the start of the interpreter's execution to allocate a single big block of memory.

I'm deferring this until the end...
