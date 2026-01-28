#include <stdio.h>

// Function to find the frame index
int findFrameIndex(int S[], int n) {
    int max_from_left[n]; // Auxiliary array to store maximum from left
    max_from_left[0] = S[0];

    // Fill the auxiliary array
    for (int i = 1; i < n; i++) {
        max_from_left[i] = (S[i] > max_from_left[i-1]) ? S[i] : max_from_left[i-1];
    }

    int max_from_right = S[n-1]; // Maximum from right
    int frame_index = -1; // Required frame index

    // Traverse the array from right to left
    for (int i = n-2; i >= 0; i--) {
        if (S[i] < max_from_right && max_from_left[i] == S[i]) {
            frame_index = i;
            break;
        }
        max_from_right = (S[i] > max_from_right) ? S[i] : max_from_right;
    }

    return frame_index;
}

int main() {
    int n;
    printf("Enter the number of frames (n) = ");
    scanf("%d", &n);

    int S[n];
    printf("Enter the frame sequence: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &S[i]);
    }

    int frame_index = findFrameIndex(S, n);
    if (frame_index != -1) {
        printf("Required frame index is %d\n", frame_index + 1);
    } else {
        printf("No such frame index exists\n");
    }

    return 0;
}