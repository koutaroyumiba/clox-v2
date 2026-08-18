# SECOND RUN THROUGH OF CRAFTING INTERPRETERS

## Challenges

In the book, there's a bunch of 'extra for experts' type challenges that we can implement for our compiler. I skipped these when I did this the first time (mostly because I didn't know what I was doing) but now, I should be able to do it.

### 1. Devise an encoding that compresses the line information for a series of instructions on the same line

- change `writeChunk()` to write this compressed form
- implement a `getLine()` function that, given the index of an instruction, determines the line where the instruction occurs

We just want to insert 'dividers' where between the code offsets for the line offsets.

e.g.
```
instruction numbers:    0 1 2 3 4 5 6
line numbers:           1 1 1 2 2 2 2

1 starts from index 0 {line:1, index:0}
2 starts from index 3 {line:2, index:3}
```

So we can just save this information in a struct. When we write, we check the previous element of this info. If it is the same line, we early return. If not, we add a new entry (this assumes that the lines are added sequentially - which I think is a okay assumption to make).

To get the line number for an instruction given its index, we want to binary search over the array, and find the line containing the instruction index.
