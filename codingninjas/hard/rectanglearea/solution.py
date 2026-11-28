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