// Monochromatic 24 by 24. Exhaustive search with translated weights.
// cc -O3 -std=c17 search.c -o search
// ./search              all profiles, no input
// ./search liste        profiles and minimum budgets only
// ./search 0 7          0 <= ID < 7
// ./search zeuge        positive control, target 36, free left height
// All geometry is generated from the even-colour board.
// The input generation and the prices use 49 translations
// of signed weights. No moment bounds are required.
// Row format is ID, sides, both words, budget, hit bit, node count.
// Any hit adds its coordinates. A hit at target 37 exits with status 3.
// -DNACHZAEHLEN checks the counts and line selection at every node.
#include <assert.h>
#include <limits.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef NDEBUG
#error "Assertions erforderlich"
#endif
enum {N=288, L=112, INNER=64, LIM=10000, UPPER=1858};
typedef uint64_t Bits;
typedef struct { Bits w[5]; } Mask;
typedef struct { Mask free; uint8_t f[L], d[L]; } Node;
static Mask line[L], block[3600], forbid[N];
static int x[N], y[N], path[40], row[N][4], quota[L], cost[N];
static int toll[L];
static uint16_t joint[N][N];
static Bits nodes;
static int target=37, number, lo, hi=INT_MAX, list;
static int minimum(int a,int b){return a<b?a:b;}
static inline int first(Bits b){
#if defined(__GNUC__)
    return __builtin_ctzll(b);
#else
    int j=0;
    while(!(b&1)){ b>>=1; ++j; }
    return j;
#endif
}
static void add(Mask *m,int p){m->w[p/64]|=(Bits)1<<(p%64);}
static inline void join(Mask *m,const Mask *a){for(int k=0;k<5;k++)m->w[k]|=a->w[k];}
// Slots 51..63 and 108..111 are unused padding with zero counts.
static int axis(int j,int i){return (i==0||i==23)?47+2*j+(i==23):INNER-1+22*j+i;}

static void geometry(void){
    int n=0;
    for(int b=0;b<24;b++)for(int a=0;a<24;a++)if((a+b)%2==0){
        int p=n++;
        x[p]=a; y[p]=b;
        row[p][0]=(a+b)/2; row[p][1]=24+(a-b+22)/2;
        row[p][2]=axis(0,a); row[p][3]=axis(1,b);
        for(int h=0;h<4;h++)add(&line[row[p][h]],p);
    }
    assert(n==N);
    int index=0;
    for(int p=0;p<N;p++)for(int q=p+1;q<N;q++)if(!joint[p][q]){
        int a=x[p]-x[q],b=y[p]-y[q], pts[24],cnt=0;
        for(int r=0;r<N;r++)if(a*(y[r]-y[q])==b*(x[r]-x[q])){
            assert(cnt<24); pts[cnt++]=r;
        }
        if(cnt<3)continue;
        ++index; assert(index<3600);
        for(int j=0;j<cnt;j++){
            add(&block[index],pts[j]);
            for(int i=0;i<j;i++){
                int u=pts[i],v=pts[j];
                assert(!joint[u][v]);
                joint[u][v]=joint[v][u]=(uint16_t)index;
            }
        }
    }
    assert(index==3519);
    // Check all line masks, including pairs on lines too short to matter.
    for(int p=0;p<N;p++)for(int q=p+1;q<N;q++)for(int r=q+1;r<N;r++){
        int col=(x[p]-x[q])*(y[r]-y[q])==(y[p]-y[q])*(x[r]-x[q]);
        assert(col==(int)((block[joint[p][q]].w[r/64]>>(r%64))&1));
        assert(col==(int)((block[joint[p][r]].w[q/64]>>(q%64))&1));
        assert(col==(int)((block[joint[q][r]].w[p/64]>>(p%64))&1));
    }
}

static inline void remove_point(Node *t,int p){
    for(int j=0;j<4;j++)--t->f[row[p][j]];
}
static inline void choose(const Node *s,Node *t,int p,int depth){
    Mask gone=forbid[p];
#if defined(__clang__)
    #pragma clang loop vectorize(disable)
#endif
    for(int j=0;j<depth;j++)join(&gone,&block[joint[p][path[j]]]);
    *t=*s;
    for(int j=0;j<4;j++){
        assert(t->d[row[p][j]]>0);
        --t->d[row[p][j]];
    }
    for(int k=0;k<5;k++){
        Bits lost=gone.w[k] & s->free.w[k];
        t->free.w[k]^=lost;
        for(;lost;lost&=lost-1)remove_point(t,64*k+first(lost));
    }
    path[depth]=p;
}

// Given residual capacity d and f free points, at least max(0,d-f)
// slots stay vacant. Each extra vacancy costs the fixed line price.
static inline int select_line(const Node *s,int *budget,int *ways){
    unsigned bad=0;
    for(int l=0;l<INNER;l++)bad|=(s->f[l]<s->d[l]);
    if(bad)return -1;
    int due=0;
    for(int l=INNER;l<L;l++){
        int miss=s->d[l]-s->f[l];
        due+=(miss>0?miss:0)*toll[l];
    }
    *budget-=due;
    int rest=*budget;
    if(rest<0)return -1;
    // For positive demand e (1 or 2), minimise the key
    // 128*(2*(f-e)+(2-e))+l to prefer fewer branches.
    // Integer division by 256 yields f-e. The remainder modulo 128 is l.
    int winner=65535;
    for(int l=0;l<INNER;l++){
        int f=s->f[l], d=s->d[l];
        int rank=2*(f-d)+(2-d);
        int score=d?128*rank+l:65535;
        winner=minimum(score,winner);
    }
    for(int l=INNER;l<L;l++){
        int f=s->f[l], d=minimum(f,s->d[l]),p=toll[l];
        // Need max(0,d-floor(rest/p)) for p>0, else 0. Here d<=2.
        int need=(p>rest)?d:((2*p>rest) && (d==2));
        int rank=2*(f-need)+(2-need);
        int score=need?128*rank+l:65535;
        winner=minimum(score,winner);
    }
    assert(winner<65535);
    *ways=winner/256+1;
    return winner%128;
}

#ifdef NACHZAEHLEN
static void audit(const Node *s,int depth,int budget,int chosen,int ways){
    int f[L]={0}, d[L];
    memcpy(d,quota,sizeof(d));
    for(int i=0;i<depth;i++)for(int j=0;j<4;j++)--d[row[path[i]][j]];
    for(int p=0;p<N;p++)if((s->free.w[p/64]>>(p%64))&1)
        for(int j=0;j<4;j++)++f[row[p][j]];
    int ok=1;
    for(int l=0;l<L;l++){
        assert(s->d[l]==d[l] && s->f[l]==f[l]);
        if(f[l]<d[l]){
            if(l<INNER)ok=0;
            else budget-=(d[l]-f[l])*toll[l];
        }
    }
    if(!ok || budget<0){assert(chosen<0);return;}
    int best=-1,n=N;
    for(int l=0;l<L;l++){
        int r=d[l];
        if(l>=INNER){
            if(toll[l]==0)continue;
            r=minimum(r,f[l])-budget/toll[l];
        }
        if(r<=0)continue;
        int w=f[l]-r+1;
        if(w<n || (w==n && r==2 && f[best]<f[l])){n=w;best=l;}
    }
    assert(best>=0 && best==chosen && n==ways);
}
#endif

// Every descent adds one point. Stale path entries beyond
// the current depth are never used.
static int search(Node *s,int depth,int budget){
    ++nodes;
    if(depth==target)return 1;
    int rest=budget, ways=0;
    int l=select_line(s,&rest,&ways);
#ifdef NACHZAEHLEN
    audit(s,depth,budget,l,ways);
#endif
    if(l<0)return 0;
    // The first new point of this line in any completion lies
    // among its first f-e+1 candidates. Delete earlier candidates.
    for(int k=0;k<5;k++){
        Bits take=s->free.w[k]&line[l].w[k];
        for(;take;take&=take-1){
            int p=64*k+first(take);
            if(cost[p]<=rest){
                Node t;
                choose(s,&t,p,depth);
                if(search(&t,depth+1,budget-cost[p]))return 1;
            }
            if(!--ways)return 0;
            s->free.w[k]&=~((Bits)1<<(p%64));
            remove_point(s,p);
        }
    }
    abort();
}

// Exact quotas for 0..23 sums, 24..46 differences and 47..50 sides
// (left, right, bottom, top). Interior lines 64..85 x and 86..107 y.
static int a(int i){
    if(i<8)return (8-i)*(10-i);
    if(i>15)return (i-15)*(i-13);
    return 0;
}
static int d(int i){
    static const int b[]={117,130,115,126,109,118,99,106,85,93,72,80,60,66,44,48,24,26,0,0,-28,-30,-60,-64,-96,-102,-136,-144,-180,-190};
    assert(abs(i)<30);
    return b[abs(i)];
}
static int charge(int p,int h,int k){
    int i=x[p]+h,j=y[p]+k;
    return a(i)+a(j)+d(i+j-23)+d(i-j)-213;
}
static void profile(const char *b,const char *u,const char *v){
    for(int l=0;l<24;l++)quota[l]=u[l]-'0';
    for(int l=0;l<23;l++)quota[24+l]=v[l]-'0';
    for(int l=0;l<4;l++)quota[47+l]=b[l]-'0';
    for(int l=64;l<108;l++)quota[l]=2;
    int budget=INT_MAX,hbest=0,kbest=0;
    int skip[N]={0},full[L]={0};
    // The upper bound is the price times quota or capacity summed over lines.
    // Subtracting 213 per point leaves exactly the cell costs
    // plus the costs of all interior vacancies.
    for(int h=-3;h<=3;h++)for(int k=-3;k<=3;k++){
        int r=-213*target;
        for(int i=0;i<24;i++)r+=quota[axis(0,i)]*a(i+h)+quota[axis(1,i)]*a(i+k);
        for(int i=0;i<24;i++)r+=quota[i]*d(2*i-23+h+k);
        for(int i=0;i<23;i++)r+=quota[24+i]*d(2*i-22+h-k);
        if(r<0)return;
        if(r<budget){budget=r;hbest=h;kbest=k;}
        // Every translation gives necessary conditions at the root.
        for(int p=0;p<N;p++)if(charge(p,h,k)>r)skip[p]=1;
        for(int i=1;i<23;i++){
            if(a(i+h)>r)full[axis(0,i)]=1;
            if(a(i+k)>r)full[axis(1,i)]=1;
        }
    }
    int id=number++;
    if(id<lo||id>=hi)return;
    if(list){printf("%d %s %s %s %d\n",id,b,u,v,budget);return;}
    for(int i=1;i<23;i++){
        toll[axis(0,i)]=a(i+hbest);
        toll[axis(1,i)]=a(i+kbest);
    }
    // A line forced full has zero vacancies in any solution.
    // A price larger than the entire budget enforces this during search.
    for(int l=64;l<108;l++)if(full[l])toll[l]=budget+1;
    Node s={0};
    for(int l=0;l<L;l++)s.d[l]=quota[l];
    for(int p=0;p<N;p++){
        int ok=!skip[p];
        cost[p]=charge(p,hbest,kbest);
        forbid[p]=(Mask){0};
        add(&forbid[p],p);
        for(int j=0;j<4;j++){
            int l=row[p][j];
            if(quota[l]==0)ok=0;
            if(quota[l]==1)join(&forbid[p],&line[l]);
        }
        if(ok){
            add(&s.free,p);
            for(int j=0;j<4;j++)++s.f[row[p][j]];
        }
    }
    nodes=0;
    int sol=search(&s,0,budget);
    printf("%d %s %s %s %d %d %llu",id,b,u,v,budget,sol,(unsigned long long)nodes);
    if(sol)for(int j=0;j<target;j++)printf(" %d,%d",x[path[j]],y[path[j]]);
    putchar('\n');fflush(stdout);
    if(sol && target==37)exit(3);
    if(!sol && target==36)abort();
}

// The unshifted slack is 8046-37*213=165.
// A vacancy at d>0 costs d. A point at d<0 costs -d.
typedef struct {char text[25]; int reversed, penalty;} Word;
static Word pool[2][LIM];
static int len[2];
static void words(int j,int i,int n,int excess,char *word){
    int t=23-j;
    if(excess>165 || n<0 || 2*(t+1-i)<n)return;
    if(i>t){
        assert(n==0);
        word[i]=0;
        char rev[25]={0};
        for(int a=0;a<i;a++)rev[a]=word[t-a];
        assert(len[j]<LIM);
        Word *w=&pool[j][len[j]++];
        strcpy(w->text,word);
        w->reversed=strcmp(word,rev)>0;
        w->penalty=excess;
        return;
    }
    int value=2*i-t, w=-d(value);
    int cap=abs(value)==23?1:2;
    for(int d=0;d<=cap;d++){
        word[i]='0'+d;
        words(j,i+1,n-d,excess+w*(d-(w<0?2:0)),word);
    }
}
static int indexarg(const char *s){
    char *end;
    long v=strtol(s,&end,10);
    assert(*s && !*end && 0<=v && v<=UPPER);
    return (int)v;
}
int main(int argc,char**argv){
    geometry();
    // Extended square covering all 49 translations and both parities.
    for(int i=-3;i<=26;i++)for(int j=-3;j<=26;j++)assert(a(i)+a(j)+d(i+j-23)+d(i-j)>=213);
    if(argc==2 && !strcmp(argv[1],"zeuge")){
        target=36;
        profile("1222","001122212222222222221200","00122222222222222222010");
        assert(number==1);return 0;
    }
    if(argc==2 && !strcmp(argv[1],"liste"))list=1;
    else if(argc==3){lo=indexarg(argv[1]);hi=indexarg(argv[2]);assert(lo<hi);}
    else assert(argc==1);
    char word[25];
    words(0,0,37,0,word);
    words(1,0,37,0,word);
    assert(len[0]==1084 && len[1]==1037);
    for(int i=0;i<len[0];i++)for(int j=0;j<len[1];j++){
        Word *A=&pool[0][i],*B=&pool[1][j];
        int used=A->penalty+B->penalty;
        if(used>165)continue;
        const char *u=A->text,*v=B->text;
        // Independent reversals apply only with four full sides.
        // Each missing side slot costs 80 at zero shift. Three
        // would exceed the available 165.
        if(!A->reversed && !B->reversed)profile("2222",u,v);
        if(used<=85)profile("1222",u,v);
        if(used<=5){
            profile("0222",u,v);profile("1122",u,v);profile("1212",u,v);profile("1221",u,v);
        }
    }
    // Check the count after completing the enumeration.
    assert(number==UPPER);
    return 0;
}
