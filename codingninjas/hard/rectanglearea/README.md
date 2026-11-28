# Rectangle Area

![Difficulty](https://img.shields.io/badge/Difficulty-Hard-red)

## Problem

# Rectangle Area
Ninja
0/200
Average time to solve is 55m
Contributed by
Achint
20 upvotes
Asked in companies
## Problem statement
Send feedback

You are given a list of rectangles where each rectangle is represented by an array of four integers (i.e. Rectangle[i]=[x1, y1, x2, y2], where x1, y1 represents the bottom left point of the rectangle and x2.y2 represents the top right point of the rectangle, you have to find the total area covered by all the rectangles in the plane.

Example :

```
Rectangles = [[0, 0, 2, 2], [1, 0, 2, 3],[1, 0, 3, 1]], 

For the given three rectangles, you can observe that the first rectangle occupies an area of 4 units and the second rectangle has an area of 3 units, but we have to keep one thing also in mind that they have an area of 3 units common overlapping among them, so we cannot include it again, so the final area which comes out for all the rectangles is 6 units.

Total Area = 6 units

```

Detailed explanation (Input/output format, Notes, Images)
 **Constraints :** 

```
1 <= T <= 10
1 <= N <=200
0 <= x1, y1, x2, y2 <= 10^9 where x1.y1 is the bottom left coordinate of rectangle and x2,y2 is top right corner of rectangle.

Time Limit  1 second.

```

 **Sample Input 1 :** 

```
2
3
0 0 2 2
1 0 2 3
1 0 3 1
2
0 0 2 2
3 0 4 4

```

 **Sample Output 1 :** 

```
6
8

```

 **Explanation :** 

```
Test Case 1

The first rectangle occupies an area of 4 units and the second rectangle has an area of 3 units but we have to keep one thing also in mind that they have an area of 3 units common overlapping among them, so we cannot include it again, so the final area which comes out for all the rectangles is 6 units.

```

```
Test Case 2

There is no overlapping for the two rectangles hence the area is 

4 + 4 = 8 units

```

 **Sample Input 2 :** 

```
2
2
0 0 1 2
1 1 3 6
1
0 0 4 4

```

 **Sample output 2 :** 

```
12
16

```

## Solution

**Language:** Python  
**Runtime:** N/A  
**Memory:** N/A  
**Submitted:** 2026-11-28T13:26:27.498Z  

```py
def rectangleArea(n, rec):
    events = []
    ys = set()

    for x1, y1, x2, y2 in rec:
        if x1 == x2 or y1 == y2:
            continue

        events.append((x1, 1, y1, y2))
        events.append((x2, -1, y1, y2))

        ys.add(y1)
        ys.add(y2)

    if not events:
        return 0

    ys = sorted(ys)
    y_index = {y: i for i, y in enumerate(ys)}

    events.sort()

    count = [0] * (len(ys) - 1)
    total_area = 0

    prev_x = events[0][0]

    for x, typ, y1, y2 in events:

        # Calculate covered vertical length
        covered_y = 0

        for i in range(len(count)):
            if count[i] > 0:
                covered_y += ys[i + 1] - ys[i]

        # Add area covered since previous x
        total_area += (x - prev_x) * covered_y

        # Update coverage
        start = y_index[y1]
        end = y_index[y2]

        for i in range(start, end):
            count[i] += typ

        prev_x = x

    return total_area
```

---

[View on Coding Ninjas](https://www.naukri.com/code360/problems/rectanglearea_1381855?interviewProblemRedirection=true&difficulty%5B%5D=Ninja&leftPanelTabValue=SUBMISSION)