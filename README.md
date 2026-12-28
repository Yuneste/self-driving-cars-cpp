# self driving cars in C++

The code from my video "C++ is the skill you need in the age of AI".

![](pics/training.gif)

round 1, the grey ones crashed

![](pics/tracks.gif)

the best car on tracks it has never seen, still crashes on one of them

Every folder is how the code looks at the end of that part. There is no 18, the threads are already in 19.

You need raylib for it. On Linux:

```
g++ car.cpp -std=c++23 -O2 -o car -lraylib
./car
```

On Windows add `-lgdi32 -lwinmm -lstdc++exp` at the end.

From part 11 on it's `train.cpp` instead of `car.cpp`, and from 14 on there is also `watch.cpp`. Run train first, it saves the best car and watch loads it.

17 and 19 use CMake and vcpkg:

```
cmake --preset release
cmake --build --preset release
./build/release/train 40 1 track1 track2 track3
```

All the tracks are in `tracks`.

![](pics/all-tracks.png)
