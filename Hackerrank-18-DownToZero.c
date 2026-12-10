#include<stdio.h>

int downToZero(int n) {
    static int dp[1000001];
    static int flag = 0;

    if (flag == 0) {

        for (int i = 0; i <= 1000000; i++)
            dp[i] = i;

        for (int i = 1; i <= 1000000; i++) {

            if (dp[i - 1] + 1 < dp[i])
                dp[i] = dp[i - 1] + 1;

            for (int j = 2; j <= i && i * j <= 1000000; j++) {

                if (dp[i] + 1 < dp[i * j])
                    dp[i * j] = dp[i] + 1;
            }
        }

        flag = 1;
    }

    return dp[n];
}

int main(){
    int n,a;
    scanf("%d",&n);
    for(int i=0;i<n;i++){
        scanf("%d",&a);
        int result=downToZero(a);
        printf("Steps:%d\n",result);
    }
    return 0;
}
