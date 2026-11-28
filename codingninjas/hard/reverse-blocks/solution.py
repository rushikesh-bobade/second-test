def getListAfterReverseOperation(head, n, b):
    if head is None:
        return None

    current = head
    new_head = None
    prev_block_tail = None

    for k in b:
        if current is None:
            break

        if k == 0:
            continue

        prev = None
        block_tail = current
        count = 0

        # Reverse current block
        while current is not None and count < k:
            next_node = current.next
            current.next = prev

            prev = current
            current = next_node
            count += 1

        # Set new head
        if new_head is None:
            new_head = prev

        # Connect previous block
        if prev_block_tail is not None:
            prev_block_tail.next = prev

        # Connect current block to remaining list
        block_tail.next = current

        prev_block_tail = block_tail

        # Ignore remaining block sizes
        if count < k:
            break

    return new_head if new_head is not None else head