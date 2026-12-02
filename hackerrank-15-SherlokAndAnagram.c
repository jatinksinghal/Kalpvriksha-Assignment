#include<stdio.h>
#include<string.h>

int sherlockAndAnagrams(char* s) {
    int n=strlen(s);
    int count=0;
    for(int len=1;len<n;len++){
        for(int i=0;i<=n-len;i++){
            int freq[26]={0};
            for(int k=i;k<i+len;k++)
                freq[s[k]-'a']++;
            for(int j=i+1;j<=n-len;j++){
                    int temp[26]={0};
                    for(int l=j;l<j+len;l++)
                        temp[s[l]-'a']++;
                    if(memcmp(freq,temp,sizeof(freq))==0) 
                        count++;
                    
                
            }
        }
    }
    return count;
}
int main(){
    int n;
    scanf("%d",&n);
    for(int i=0;i<n;i++){
        char s[100];
        scanf("%s",s);
        printf("%d\n",sherlockAndAnagrams(s));
    }
    return 0;
}
