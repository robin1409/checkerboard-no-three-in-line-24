// Second implementation. Input rows contain
// ID, sides, sum word, difference word, minimum budget.
// Recompute all prices and all search trees.
// Same ordering as search.c. Use cell lists and recount at every step.
// cc -O3 -std=c17 replay.c -o replay
// cut -d' ' -f1-5 results.txt | ./replay
// -DNACHZAEHLEN checks every child using determinants.
#include <assert.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef NDEBUG
#error "Assertions erforderlich"
#endif
enum { P=288, L=95, EXACT=51, SLOPES=24*47 };
static int X[P],Y[P],capacity[L],fee[L],price[P],selected[37],goal=37;
static uint16_t slope[P][P];
static uint8_t on[P][4];
static unsigned long long visits,seen[SLOPES];
static int max(int a,int b){return a>b?a:b;}
static int min(int a,int b){return a<b?a:b;}
static int axis(int f,int x){
    if(x==0||x==23)return 47+2*f+x/23;
    return 50+22*f+x;
}
static void board(void){
    for(int p=0;p<P;p++){
        int y=p/12,x=2*(p%12)+y%2;
        X[p]=x;Y[p]=y;
        on[p][0]=(x+y)/2;
        on[p][1]=(x-y+22)/2+24;
        on[p][2]=axis(0,x);
        on[p][3]=axis(1,y);
        for(int q=0;q<p;q++){
            int u=x-X[q],v=y-Y[q],a=abs(u),b=v;
            while(b){int t=a%b; a=b; b=t;}
            assert(a>0 && (v>0||u>0));
            int j=47*(v/a)+u/a+23;
            assert(j>0 && j<SLOPES);
            slope[p][q]=slope[q][p]=(uint16_t)j;
        }
    }
}
// Sums, differences, columns, rows. Reduced directions as in board.
static const int axisdir[4]={47-1+23,47+1+23,47+23,1+23};
static int walk(const uint16_t *cells,int n,int used,int credit){
    ++visits;
    assert(visits!=0);
    if(used==goal)return 1;
    // Recount available cells on each line at every node.
    uint8_t f[L]={0};
    for(int i=0;i<n;i++){
        const uint8_t *t=on[cells[i]];
        ++f[t[0]]; ++f[t[1]]; ++f[t[2]]; ++f[t[3]];
    }
    int rest=credit;
    for(int l=0;l<EXACT;l++)if(f[l]<capacity[l])return 0;
    for(int l=EXACT;l<L;l++)rest-=max(0,capacity[l]-f[l])*fee[l];
    if(rest<0)return 0;
    int which=-1,ways=P+1,need=0;
    for(int l=0;l<L;l++){
        int r=capacity[l];
        if(l>=EXACT){
            if(!fee[l]||!r||!f[l])continue;
            r=min(r,f[l])-rest/fee[l];
        }
        if(r<=0)continue;
        int w=f[l]+1-r;
        if(w<ways||(w==ways&&r>need)){which=l;ways=w;need=r;}
    }
    assert(which>=0 && ways>0);
    for(int i=0;i<n;i++){
        int p=cells[i];
        int j0=0;
        while(j0<4 && on[p][j0]!=which)++j0;
        if(j0==4)continue;
        if(price[p]<=rest){
            // Block directions from p to earlier selected points.
            // Every marking phase leads to exactly one recursive call.
            // That call advances visits before returning. Counter overflow
            // aborts the run, so no old marker can affect the next child.
            for(int j=0;j<used;j++)seen[slope[p][selected[j]]]=visits;
            selected[used]=p;
            for(int j=0;j<4;j++){
                int l=on[p][j];
                assert(capacity[l]>0);
                if(--capacity[l]==0)seen[axisdir[j]]=visits;
            }
            uint16_t child[P];
            int m=0;
            // Remove earlier candidates of the chosen line from the prefix.
            // Omit the chosen point itself.
            for(int z=0;z<i;z++){
                int q=cells[z],d=slope[p][q];
                child[m]=(uint16_t)q;
                // Logical conjunction of two zero-or-one values.
                m+=(seen[d]!=visits) & (d!=axisdir[j0]);
            }
            for(int z=i+1;z<n;z++){
                int q=cells[z];
                child[m]=(uint16_t)q;
                m+=seen[slope[p][q]]!=visits;
            }
#ifdef NACHZAEHLEN
            int v=0;
            for(int z=0;z<n;z++){
                int q=cells[z],keep=q!=p;
                for(int j=0;j<4;j++)if(!capacity[on[q][j]])keep=0;
                if(z<=i && on[q][j0]==which)keep=0;
                for(int j=0;j<used && keep;j++){
                    int t=selected[j];
                    if((X[p]-X[t])*(Y[q]-Y[t])==(Y[p]-Y[t])*(X[q]-X[t]))keep=0;
                }
                if(keep){assert(v<m&&child[v]==q);++v;}
            }
            assert(v==m);
#endif
            if(walk(child,m,used+1,credit-price[p]))return 1;
            for(int j=0;j<4;j++)++capacity[on[p][j]];
        }
        if(--ways==0)return 0;
    }
    abort();
}
// A=(t+1)^2-1. The doubled diagonal price includes
// 27*(n%2) to account for parity, plus 6 for n=9.
static int A(int i){
    int u=max(1,(abs(2*i-23)-5)/2);
    return u*u-1;
}
static int D(int j){
    int n=abs(j);
    return (234+27*(n%2)+10*max(0,n-9)+6*(n==9)-n*n)/2;
}
static int readword(int l,const char *s,int length){
    assert((int)strlen(s)==length);
    int sum=0;
    for(int j=0;j<length;j++){
        assert('0'<=s[j] && s[j]<='2');
        capacity[l+j]=s[j]-'0';
        sum+=capacity[l+j];
    }
    return sum;
}
static int check(char *b,char *u,char *v,int start){
    assert(readword(0,u,24)==goal && readword(24,v,23)==goal);
    readword(47,b,4);
    for(int l=EXACT;l<L;l++)capacity[l]=2;
    int forbidden[P]={0},tight[L]={0},best=INT_MAX,h0=0,k0=0;
    for(int k=3;k>=-3;k--)for(int h=3;h>=-3;h--){
        int w[L],limit=-213*goal;
        for(int x=0;x<24;x++){
            w[x]=D(2*x-23+h+k);
            if(x<23)w[x+24]=D(2*x-22+h-k);
            w[axis(0,x)]=A(x+h);
            w[axis(1,x)]=A(x+k);
        }
        for(int l=0;l<L;l++)limit+=w[l]*capacity[l];
        assert(limit>=0);
        // Break ties by taking the lexicographically least shift.
        int take=limit<best;
        if(limit==best)take=h<h0||(h==h0&&k<k0);
        if(take){best=limit;h0=h;k0=k;}
        for(int l=EXACT;l<L;l++){
            if(w[l]>limit)tight[l]=1;
            if(take)fee[l]=w[l];
        }
        for(int p=0;p<P;p++){
            int z=-213;
            for(int j=0;j<4;j++)z+=w[on[p][j]];
            assert(z>=0);
            if(z>limit)forbidden[p]=1;
            if(take)price[p]=z;
        }
    }
    assert(start==best);
    for(int l=EXACT;l<L;l++)if(tight[l])fee[l]=best+1;
    int n=0;
    uint16_t cells[P];
    for(int p=0;p<P;p++){
        for(int j=0;j<4;j++)if(!capacity[on[p][j]])forbidden[p]=1;
        if(!forbidden[p])cells[n++]=(uint16_t)p;
    }
    memset(seen,0,sizeof(seen));
    visits=0;
    return walk(cells,n,0,start);
}
int main(int argc,char **argv){
    if(argc==2 && !strcmp(argv[1],"zeuge"))goal=36;
    else assert(argc==1);
    board();
    for(int p=0;p<P;p++)for(int q=0;q<p;q++)for(int j=0;j<4;j++)
        assert((slope[p][q]==axisdir[j])==(on[p][j]==on[q][j]));
    for(int p=0;p<P;p++)for(int q=0;q<p;q++)for(int r=0;r<q;r++){
        int col=(X[p]-X[q])*(Y[r]-Y[q])==(Y[p]-Y[q])*(X[r]-X[q]);
        assert(col==(slope[p][q]==slope[p][r]));
        assert(col==(slope[q][p]==slope[q][r]));
        assert(col==(slope[r][p]==slope[r][q]));
    }
    for(int i=-3;i<=26;i++)for(int j=-3;j<=26;j++)
        assert(A(i)+A(j)+D(i+j-23)+D(i-j)>=213);
    char line[256],b[5],u[25],v[24],tail;
    int idx,start,count=0;
    while(fgets(line,sizeof(line),stdin)){
        assert(sscanf(line,"%d %4s %24s %23s %d %c",&idx,b,u,v,&start,&tail)==5);
        int hit=check(b,u,v,start);
        printf("%d %s %s %s %d %d %llu",idx,b,u,v,start,hit,visits);
        if(hit)for(int j=0;j<goal;j++)printf(" %d,%d",X[selected[j]],Y[selected[j]]);
        putchar('\n');
        assert(fflush(stdout)==0);
        if(hit && goal==37)return 3;
        assert(hit||goal==37);
        ++count;
    }
    assert(feof(stdin)&&count>0);
    return 0;
}
