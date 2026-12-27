#set document(author: "Robin Löbbecke", title: "The monochromatic no-three-in-line number of the 24 × 24 grid")
#let ink = rgb("112f44")
#let body = rgb("203849")
#let teal = rgb("006d64")
#let light = rgb("e8f4f1")
#let gray = rgb("536d79")
#let edge = rgb("cedde2")
#let ui = "DejaVu Sans"
#let tag(t) = text(font:ui,weight:"bold",tracking:0.65pt,size:8pt,fill:teal,t)
#let head(t) = block(above:0pt,below:12pt)[#text(font:ui,weight:"bold",tracking:-0.35pt,size:19pt,fill:ink,t)]
#let sub(t) = block(above:11pt,below:5pt)[#text(font:ui,weight:"bold",size:12pt,fill:ink,t)]
#let bar(t) = block(width:100%,fill:light,stroke:(left:2pt+teal),inset:(x:11pt,y:8pt),t)
#let small(t) = text(size:10.6pt,fill:gray,t)
#let src(url,t) = link(url,text(fill:teal,underline(t)))
#let cohen = "https://github.com/cohenmax95/checkerboard-no-three-in-line-n24/blob/v1.1.0/"
#let runs = "https://github.com/Grisha-Pochuev/monochromatic-no-three-in-line-solver/blob/cc7f769c6d1fc59bc642db5e4d6326f4db3d9901/24x24/runs/"
#let gridtable(cols, ..items) = block(above:8pt,below:8pt)[
  #set text(size:9.3pt, font:ui)
  #table(columns:cols,align:(i,j)=>if i==0 {left} else {right},inset:(x:6pt,y:5.25pt),
  stroke:none,fill:(i,j)=>if j==0 {ink} else if calc.even(j) {light} else {white},
  ..items.pos().enumerate().map(((i,v))=>if i < cols.len() {text(fill:white,weight:"bold",v)} else {v}))
]
#set page(paper:"a4",margin:(x:20mm,top:21mm,bottom:21mm),
 header:context [
   #tag[DISCRETE GEOMETRY  /  M24] #h(1fr) #text(font:ui,size:8pt,fill:gray)[Version 1.0.0   ·   27 December 2026]
   #v(1mm)
   #line(length:100%,stroke:0.55pt+edge)
 ],
 footer:context [
   #line(length:100%,stroke:0.55pt+edge)
   #v(1mm)
   #text(font:ui,size:8pt,fill:gray)[Monochromatic no-three-in-line #h(1fr) #counter(page).display("1 / 1",both:true)]
 ])
#set text(font:"Libertinus Serif",size:12pt,fill:body,lang:"en")
#set par(justify:true,leading:0.68em,spacing:0.95em)
#show math.equation.where(block:true): set block(above:7pt,below:7pt)
#show math.equation.where(block:false): it => box(it)
#let chess = {
 let a = 2.45mm
 block(width:24*a,height:24*a)[
  #for x in range(24) {
    for y in range(24) {
      if calc.even(x+y) {place(top+left,dx:x*a,dy:(23-y)*a,rect(width:a,height:a,fill:rgb("d9e8e9")))}
    }
  }
  #for (x,y) in ((0, 14), (1, 11), (1, 15), (2, 4), (2, 20), (3, 7), (3, 13), (4, 0), (4, 4), (5, 17), (5, 21), (6, 2), (6, 18), (7, 23), (9, 1), (10, 2), (10, 18), (13, 15), (14, 22), (15, 3), (15, 21), (16, 10), (16, 22), (17, 1), (17, 3), (18, 6), (19, 19), (19, 23), (20, 0), (20, 14), (21, 11), (21, 19), (22, 12), (22, 20), (23, 7), (23, 9)) {
    place(top+left,dx:(x+0.125)*a,dy:(23.125-y)*a,circle(radius:0.375*a,fill:teal))
  }
  #place(top+left,rect(width:24*a,height:24*a,stroke:0.5pt+edge))
 ]
}
#head[The monochromatic no-three-in-line number\ of the 24 × 24 grid]
#block(above:1pt,below:10pt)[
  #text(font:ui,weight:"bold",size:11pt,fill:teal)[Robin Löbbecke]
  #h(8pt) #text(font:ui,size:9pt)[#src("https://creativecommons.org/licenses/by/4.0/")[CC BY 4.0]]
  #h(1fr) #text(font:ui,size:9pt)[#src("https://github.com/robin1409/checkerboard-no-three-in-line-24")[Source code and verification guide]]
]
#bar[*Theorem.* On either colour of a $24 times 24$ checkerboard the largest set with no three points on any Euclidean line has size *36*. The upper bound uses exhaustive integer search.]
#v(2pt)
#grid(columns:(1fr,auto),gutter:6mm,[
  #sub[The lower bound]
  Work in $0 <= x,y <= 23$ with integer coordinates. The reflection $x mapsto 23-x$ exchanges colours and preserves collinearity. Keep the 288 cells with $x+y$ even.

  Max Cohen’s #src(cohen+"construction_p0_36.json")[36-point construction] is shown at right, with $(0,0)$ at the lower left. The accompanying checker lists the points and verifies distinctness, colour, bounds and all 7,140 nonzero determinants.

  Any admissible set with more than 36 points contains a subset of size 37. It suffices to exclude 37.
],align(horizon,chess))
#small[For background on the four-direction relaxation see #src("https://arxiv.org/pdf/2605.09215v2")[Thomas Prellberg, No-three-in-line sets on the checkerboard grid]. Here the board size is fixed at 24.]
#sub[A signed extension of the line weights]
The key is to price the same set several times, shifting the weights relative to the board. Starting from #src(cohen+"dual_certificates.json")[Cohen’s weights], allow negative prices on diagonals whose counts will be fixed. Write $z_+ = max(0,z)$ and use brackets for indicators. For integers $i,n$, define
$ t = max(0,8-i,i-15), quad a(i) = t(t+2), $
$ 2d(n) = 234+27 (abs(n) mod 2) - n^2 + 10(abs(n)-9)_+ + 6[abs(n)=9]. $
#bar[*Cover lemma.* For every $i,j in ZZ$, the cell cost
$ c(i,j) = a(i)+a(j)+d(i+j-23)+d(i-j)-213 $
is nonnegative. Equality holds at $(20,12)$, so the extra 3 in $d(9)$ is necessary if all other prices and the target 213 are fixed.]
*Proof.* Sort $abs(2i-23), abs(2j-23)$ as $r >= s$. Both are odd and positive. The numbers $p=(r+s)/2$ and $q=(r-s)/2$ are $abs(i+j-23),abs(i-j)$ in decreasing order, with opposite parities. Put $e(w)=-3[w=1]+[w=5]$. For $w=abs(2i-23)$ we have
$ 4a(i)=w^2-10w+21+4e(w), $
by substitution for $w=1,3,5$ and by $t=(w-7)/2$ otherwise. Using $r^2+s^2=2(p^2+q^2)$ and $r+s=2p$ cancels the squares and gives
$ c(i,j)=5(9-p)_+ +5(q-9)_+ +3[p=9]+3[q=9]+e(r)+e(s). $
A negative term requires $s=1$. If $r=1$ too, the cost is 34. Otherwise $p=q+1$, so one of them equals 9 or one of the first two terms is at least 5. This covers the possible loss of 3. At $(20,12)$ the four prices are $35,0,93,85$, summing to 213. #h(1fr) $square$
#pagebreak()
#head[From four projections to 1,858 cases]
#sub[Exact counts and spare capacity]
Assume an admissible set $S$ of size 37 on the even colour. Each column, row or diagonal contains at most two points. Record the counts on the two diagonal families as words $u,v$ in increasing index order, including all zeros.
$ U=x+y-23 in {-23,-21,dots,23}, quad V=x-y in {-22,-20,dots,22}. $
Both words sum to 37. At $U=plus.minus 23$ there is only one cell. Write $b$ for the four counts in order left, right, bottom, top. A corner contributes to both of its sides. Let $Q_i^x,Q_i^y$ be the prescribed counts at the ends of the axes and 2 at every interior index $i$. For a translation $(h,k)$ put
$ B(h,k) = sum_(i=0)^23 (Q_i^x a(i+h)+Q_i^y a(i+k)) - 37 dot 213 $
$ + sum_U u_U d(U+h+k) + sum_V v_V d(V+h-k). $
Let $E_i^x,E_i^y$ count unused interior slots. Summing the cover over $S$ gives the exact identity
#bar[$ B(h,k)=sum_((x,y) in S) c(x+h,y+k) + sum_(i=1)^22 (E_i^x a(i+h)+E_i^y a(i+k)) >= 0. $]
The diagonal terms are exact because the words specify their multiplicities. This is what permits signed prices. A translation changes only the prices.
#sub[Complete enumeration]
At zero shift the axes contribute at most $4 sum_(i=0)^23 a(i)=2208$. The two diagonal bounds $2 sum d(n)_+$ over the respective indices are 3172 and 2666. Thus $8046-37 dot 213=165$ units remain. Each missing side slot costs $a(0)=a(23)=80$, so at most two can be missing.

Transposition and the half-turn act transitively on the sides and preserve colour. Place any deficient side on the left. If two sides have count one, keep all three choices for the second side. This gives the six columns below. For *2222 only*, transposition reverses $v$ and its composition with the half-turn reverses $u$. Keep each word lexicographically no larger than its reverse. Other types retain every orientation.

Enumerate the digits $z$ of each word up to their capacities, retaining sum 37 and total penalty at most 165. Each digit costs $2d(n)_+ - z d(n) >= 0$. This gives 1,084 and 1,037 words. Pair them when their combined penalty is at most 165, 85 or 5 for zero, one or two missing side slots. Discard a profile if any $B(h,k)<0$ with $max(abs(h),abs(k))<=R$.
#gridtable((1fr,1fr,1fr,1fr,1fr,1fr,1fr,1.1fr),
 [Radius],[2222],[1222],[0222],[1122],[1212],[1221],[Total],
 [0],[5,495],[656],[4],[4],[4],[4],[6,167],
 [1],[1,824],[179],[1],[0],[0],[0],[2,004],
 [2],[1,690],[169],[1],[0],[0],[0],[1,860],
 [3],[1,688],[169],[1],[0],[0],[0],[*1,858*])
#small[All 49 shifts are valid individually. Completeness of the upper bound needs no assumption that they are optimal. The appendix investigates their redundancy.]
#pagebreak()
#head[The exhaustive search]
#sub[Initial state]
For each surviving profile mark a cell unavailable if any of the 49 shifts makes its cost exceed that shift’s budget. Remove cells on zero-quota lines. Mark an interior axis line full if any shift makes even one vacancy too expensive. Both tests follow from the identity on page 2.

Use the lexicographically first shift attaining the least budget $B$. Charge each point its cost at this shift and each interior vacancy its axis price $w$. Set $w=B+1$ on marked lines. Any solution has zero vacancies there, so its total cost stays $B$.
#sub[One recursive step]
The 47 diagonals and four sides have exact quotas. The 44 interior rows and columns each have capacity two. On each line let $d$ be the remaining quota or capacity and $f$ the number of available cells. Order the cells by $y$, then $x$.

*Reserve unavoidable vacancies.* Fail if an exact line has $f<d$. Subtract the costs of chosen points from $B$, then reserve $w(d-f)_+$ on each interior line. Fail if the remainder $R$ is negative. Every future point has cost at most $R$. On an exact line the remaining demand is $e=d$. On an interior line each extra vacancy costs $w$, so the number of new points is at least
$ e = cases(max(0,min(d,f)-floor(R/w)) & "if" w>0, 0 & "if" w=0.) $

*Branch on the first new point.* Pick a line with $e>0$. Such a line exists below depth 37 by the sum of the diagonal quotas. In any completion the first new point on this line lies among the first $f-e+1$ available cells. Branch once per candidate of cost at most $R$, deleting all earlier cells of this line in its branch. This partitions all possible completions. To keep the tree small, the programs minimise $f-e+1$ and break ties in favour of larger $e$, then by line order.

*Update.* Remove the new point from availability and close saturated lines. For each earlier point, delete all cells collinear with it and the new point. This tests every slope. Recompute the reserves in the child, avoiding double counting. Any solution must reach depth 37.
#sub[Complete runs]
The program #text(font:"DejaVu Sans Mono",size:9pt)[search.c] builds the profiles from scratch. #text(font:"DejaVu Sans Mono",size:9pt)[replay.c] takes their IDs, sides, two words and minimum budgets as input and recomputes the budgets and trees.
#gridtable((1.1fr,1fr,2fr,1fr),
 [Sides],[Profiles],[Nodes],[Hits],
 [0222],[1],[3,487,420],[0],
 [1222],[169],[4,196,024,905],[0],
 [2222],[1,688],[86,001,150,581],[0],
 [*Total*],[*1,858*],[*90,200,662,906*],[*0*])
The two C17 programs use line masks and reduced directions respectively. They share the branching rule and order. They agreed on every row including node counts. No branch reached 37. Together with the construction this proves the theorem. #h(1fr) $square$

#small[Cross-check against #src(runs+"2026-12-19-astra-team-r10-singleton-y4-min-cover/RANKING.json")[Grisha Pochuev’s R10 data]. The words of profiles 201 and 274 occur in rows 1605 and 1763 (zero-based), with the singleton’s height free. Neither earlier exclusions nor a fixed height are assumed.]
#pagebreak()
#head[Appendix · How many shifts matter?]
#bar[For the 6,167 representatives after the unshifted test, *19 further shifts* suffice to reject exactly 4,309 profiles. *31 shifts* including the origin preserve all initial decisions. Both counts are minimal among fixed subsets of all integer translations under the criteria below.]
#sub[Bounding the infinite family]
Fix $k$ and increase $h>=70$ by one. Since $a(i+h)=(i+h-14)^2-1$, the column contribution increases by
$ m(2h+1) + 2 sum_i Q_i^x (i-14), quad m=sum_i Q_i^x >=46. $
The latter term is at least $-276$, since it starts at $-240$ with all slots and at most two slots are lost, each subtracting at most 18. The two parity terms together are constant because the words have equal sums and their translated indices have opposite parities. The change from the diagonal squares is
$ -37(2h+1) - sum_U u_U U - sum_V v_V V. $
The two index sums together have magnitude at most $11 dot 23 + 9 dot 22 = 451$. Start with two copies of each index, summing to zero, and remove 11 or 9 entries. This works even for incompatible words. The remaining part $5(abs(n)-9)_+ +3[abs(n)=9]$ changes by at most 5 per unit. Thus
$ B(h+1,k)-B(h,k) >= 9(2h+1)-276-451-370 = 18h-1088 > 2h+17. $
The same bound holds outwards in every direction by reversing both axes or exchanging them. At radius $t=max(abs(h),abs(k))>=8$ the largest interior vacancy price is $A_t=(t+8)^2-1$. This exceeds 165 and all cell costs, bounded on page 1 by $45+5(t+2)+8$ since $q<=t+11$. Also $A_(t+1)-A_t=2t+17$. Reduce a largest coordinate in absolute value by one until reaching radius 70. Each such step strictly decreases both $B$ and $B-A_t$, including ties in the radius.
#sub[Finite check and minimality]
The optional script #text(font:"DejaVu Sans Mono",size:9pt)[shifts.py] tests every profile through radius 70. All budgets on ring 70 are nonnegative. For survivors, no shift beyond radius 3 attains the minimum. Rings 4 to 7 add no cell or vacancy flags and $B-A_t>=62$ on rings 8 through 70. The preceding bound handles every larger shift.

*Rejections alone.* Collect the negative-budget shifts for each rejected profile. Singleton sets force 16 distinct shifts. Four distinct sets remain unhit. The first three below are pairwise disjoint.
$ {(-3,-1),(-2,-2),(-2,-1)}, quad {(-1,2),(-1,3),(0,2)}, $
$ {(0,-3),(0,-2),(1,-3),(1,-2)}, quad {(1,-3),(1,-2),(2,-3),(2,-2)}. $
The shifts $(-2,-1),(-1,2),(1,-2)$ hit all four. This proves the minimum of 19.

*Full initial data.* Require the chosen minimizing shift and all 288 cell flags and 44 vacancy flags before applying zero quotas. Collect every chosen shift and every sole cause of any flag. This forces 31 distinct shifts. Their union reproduces every flag and includes the 19 above. The original runs used all 49. Reducing the tests preserves the same search trees.

#small[OpenAI Codex contributed substantially to the derivation, implementation and writing. Lean verifies the cover lemma. The full search runs outside Lean. This version has not undergone independent peer review.]
