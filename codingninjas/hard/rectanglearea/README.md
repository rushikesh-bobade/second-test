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

**Language:** Java  
**Runtime:** N/A  
**Memory:** N/A  
**Submitted:** 2026-11-28T13:27:11.280Z  

```java
import java.util.*;

public class Solution {

    public static int rectangleArea(int n, int[][] rectangles) {

        TreeSet<Integer> ySet = new TreeSet<>();
        ArrayList<int[]> events = new ArrayList<>();

        for (int[] r : rectangles) {
            int x1 = r[0], y1 = r[1];
            int x2 = r[2], y2 = r[3];

            if (x1 == x2 || y1 == y2) continue;

            events.add(new int[]{x1, 1, y1, y2});
            events.add(new int[]{x2, -1, y1, y2});

            ySet.add(y1);
            ySet.add(y2);
        }

        if (events.isEmpty()) return 0;

        ArrayList<Integer> ys = new ArrayList<>(ySet);

        HashMap<Integer, Integer> index = new HashMap<>();

        for (int i = 0; i < ys.size(); i++) {
            index.put(ys.get(i), i);
        }

        events.sort((a, b) -> Integer.compare(a[0], b[0]));

        int[] count = new int[ys.size()];
        long area = 0;

        int prevX = events.get(0)[0];

        for (int[] event : events) {

            int x = event[0];
            int type = event[1];
            int y1 = event[2];
            int y2 = event[3];

            long coveredY = 0;

            for (int i = 0; i < ys.size() - 1; i++) {
                if (count[i] > 0) {
                    coveredY += (long) ys.get(i + 1) - ys.get(i);
                }
            }

            area += ((long) x - prevX) * coveredY;

            int start = index.get(y1);
            int end = index.get(y2);

            for (int i = start; i < end; i++) {
                count[i] += type;
            }

            prevX = x;
        }

        return (int) area;
    }
}
```

---

[View on Coding Ninjas](https://www.naukri.com/code360/problems/rectanglearea_1381855?interviewProblemRedirection=true&difficulty%5B%5D=Ninja&leftPanelTabValue=SUBMISSION)