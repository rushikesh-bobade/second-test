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