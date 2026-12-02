#include<stdio.h>
#include<string.h>

int minimumMoves(int grid_count, char** grid, int startX, int startY, int goalX, int goalY) {
    int n = grid_count;
    int dist[n][n];
    int qx[n*n], qy[n*n];
    int front = 0, rear = 0;

    for(int i=0; i<n; i++)
        for(int j=0; j<n; j++)
            dist[i][j] = -1;

    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    qx[rear] = startX;
    qy[rear++] = startY;

    dist[startX][startY] = 0;

    while(front < rear) {
        int x = qx[front];
        int y = qy[front++];

        if(x == goalX && y == goalY)
            return dist[x][y];

        for(int i=0; i<4; i++) {
            int a = x + dx[i];
            int b = y + dy[i];

            while(a>=0 && a<n && b>=0 && b<n
                  && grid[a][b]!='X') {

                if(dist[a][b] == -1) {
                    dist[a][b] = dist[x][y]+1;

                    qx[rear] = a;
                    qy[rear++] = b;
                }

                a += dx[i];
                b += dy[i];
            }
        }
    }
    return -1;
}
int main(){
    int n;
    scanf("%d",&n);
    char str[n][n+1];
    char *grid[n];
    for(int i=0;i<n;i++){
        scanf("%s",str[i]);
        grid[i]=str[i];
    }
    int startX , startY, goalX , goalY;
    scanf("%d %d %d %d",&startX,&startY,&goalX,&goalY);
    int result=minimumMoves(n,grid,startX,startY,goalX,goalY);
    printf("%d",result);
    return 0;
}
