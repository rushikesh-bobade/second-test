long long merge(long long *arr, long long *temp,
                int left, int mid, int right) {

    int i = left;
    int j = mid + 1;
    int k = left;

    long long invCount = 0;

    while (i <= mid && j <= right) {

        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        }
        else {
            temp[k++] = arr[j++];

            // All remaining elements in the left half
            // form inversions with arr[j - 1]
            invCount += (mid - i + 1);
        }
    }

    while (i <= mid) {
        temp[k++] = arr[i++];
    }

    while (j <= right) {
        temp[k++] = arr[j++];
    }

    for (int x = left; x <= right; x++) {
        arr[x] = temp[x];
    }

    return invCount;
}

long long mergeSort(long long *arr, long long *temp,
                    int left, int right) {

    long long invCount = 0;

    if (left < right) {
        int mid = left + (right - left) / 2;

        invCount += mergeSort(arr, temp, left, mid);
        invCount += mergeSort(arr, temp, mid + 1, right);

        invCount += merge(arr, temp, left, mid, right);
    }

    return invCount;
}

long long getInversions(long long *arr, int n) {
    long long *temp = new long long[n];

    long long result = mergeSort(arr, temp, 0, n - 1);

    delete[] temp;

    return result;
}