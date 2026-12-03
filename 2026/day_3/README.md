# AoC 2026, Day 3
Initial idea about completing today's challenge in random programming language quickly faded away, when I first saw the listing.

Day 3 really put my IQ to the test and after a long while, I finally pushed myself to think deeply and come up with custom solution for a complex problem.

## Part 1
Pretty straightforward - find the squares in map of trees. There are millions of possible approaches how you can write this solution. I chose this brute-force one:

1. Go through matrix one by one cell, until you find a tree.
2. From that tree, search the row for another tree that comes after it.
3. With calculated side, check corresponding positions of other 2 vertices. If there are trees on both, you have found a square.

Do this for the whole map. Surely, there are ways how you can optimize this algorithm (shrinking bounds by length of the side of the square etc.), but still, you won't beat O(n^2) complexity, at most you can shrink it by few iterations.


## Part 2
This one blew my mind once I saw it - I immediately realised the amount of edge-cases you have to check and amount of segfaults I will get in the process.

Again, brute-force solution - you can also do mathematically more correct solution with vectors, but I figured out my own way:

1. Find the base tree.
2. Search lower portion of the map - to the right and down from the base tree until you find another one.
3. Calculate predicted positions of remaining 2 vertices with this formula, assuming the square has vertices ABCD from the top-left clockwise:

$`C=[B_x+(B_y-A_y);B_y+(A_x-B_x)]`$<br>
$`D=[A_x+(B_y-A_y);A_y+(A_x-B_x)]`$<br>

I don't know if this is valid formula, but it worked for me.

## Conclussion
Most of the time, I fought with C syntax and edge-cases. Last 30 minutes, I was finding reason of segfault, that was thrown only on full dataset. It turned out I wasn't checking boundaries for left border of map, so algorithm went into negative array indices without damn GCC telling me what the hell is wrong... :)