#include<stdio.h>
long largestRectangle(int h_count, int* h) {
    int stack[h_count];
    int top = -1;
    long maxArea = 0;

    for (int i = 0; i <= h_count; i++) {

        int curr = (i == h_count) ? 0 : h[i];

        while (top != -1 && h[stack[top]] > curr) {

            int height = h[stack[top--]];

            int width;

            if (top == -1)
                width = i;
            else
                width = i - stack[top] - 1;

            long area = (long)height * width;

            if (area > maxArea)
                maxArea = area;
        }

        if (i < h_count)
            stack[++top] = i;
    }

    return maxArea;
}
int main(){
    int n;
    scanf("%d",&n);
    int arr[n];
    for(int i=0;i<n;i++){
        scanf("%d",&arr[i]);
    }
    long result=largestRectangle(n,arr);
    printf("Maximum Area:%ld",result);
    return 0;
}
