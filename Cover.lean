import Mathlib.Tactic.Linarith
import Mathlib.Tactic.Ring

/- The signed cover on the whole integer lattice. No external data or search. -/
namespace TranslatedCover
set_option maxHeartbeats 1500000

def mag (z : ℤ) := if 0 ≤ z then z else -z
def axis (i : ℤ) : ℤ :=
  let t := max 0 (max (8-i) (i-15))
  t*(t+2)
def bump (w : ℤ) : ℤ := if w=9 then 3 else 0
def corr (w : ℤ) : ℤ := if w=1 then -3 else if w=5 then 1 else 0
def adj (w : ℤ) := 5 * max 0 (w-9) + bump w
def diag (n : ℤ) : ℤ :=
  let w := mag n
  (234+27*(w%2)-w^2)/2 + adj w

lemma axis_eq (i : ℤ) :
    4*axis i = (mag (2*i-23))^2-10*mag (2*i-23)+21+4*corr (mag (2*i-23)) := by
  by_cases h : i ≤ 8
  · have e : mag (2*i-23) = 23-2*i := by unfold mag; split <;> omega
    rw [e, show corr (23-2*i)=0 by unfold corr; split_ifs <;> omega]
    unfold axis
    rw [show max 0 (max (8-i) (i-15)) = 8-i by omega]
    ring
  by_cases g : i ≥ 15
  · have e : mag (2*i-23) = 2*i-23 := by unfold mag; split <;> omega
    rw [e, show corr (2*i-23)=0 by unfold corr; split_ifs <;> omega]
    unfold axis
    rw [show max 0 (max (8-i) (i-15)) = i-15 by omega]
    ring
  have : i=9 ∨ i=10 ∨ i=11 ∨ i=12 ∨ i=13 ∨ i=14 := by omega
  rcases this with h|h|h|h|h|h <;> subst i <;> decide

lemma twice (z : ℤ) :
    2*diag z = 234+27*(mag z%2)-(mag z)^2+2*adj (mag z) := by
  simp only [diag]
  generalize mag z = x
  have eq : x%2=0 ∨ x%2=1 := by omega
  rcases eq with e|e
  · have : x^2 = 4*(x/2)^2 := by
      calc x^2 = (2*(x/2))^2 := congrArg (· ^ 2) (by omega : x = 2*(x/2))
           _ = _ := by ring
    omega
  · have : x^2 = 4*(x/2)^2+4*(x/2)+1 := by
      calc x^2 = (2*(x/2)+1)^2 := congrArg (· ^ 2) (by omega : x = 2*(x/2)+1)
           _ = _ := by ring
    omega

lemma residual (p q : ℤ) (hq : 0 ≤ q) (hp : q < p) :
    0 ≤ 5*max 0 (9-p) + 5*max 0 (q-9) + bump p + bump q + corr (p+q) + corr (p-q) := by
  unfold bump corr
  split_ifs <;> omega

lemma mag_sq (z : ℤ) : (mag z)^2=z^2 := by unfold mag; split <;> ring

lemma geom (i j : ℤ) :
    let p := max (mag (i+j-23)) (mag (i-j))
    let q := min (mag (i+j-23)) (mag (i-j))
    0 ≤ q ∧ q < p ∧ (mag (i+j-23))%2 + (mag (i-j))%2 = 1 ∧
    ((mag (2*i-23)=p+q ∧ mag (2*j-23)=p-q) ∨
     (mag (2*j-23)=p+q ∧ mag (2*i-23)=p-q)) := by
  dsimp only [mag]
  split_ifs <;> omega

def excess (p q : ℤ) :=
  5*max 0 (9-p) + 5*max 0 (q-9) + bump p + bump q + corr (p+q) + corr (p-q)

theorem identity (i j : ℤ) :
    axis i + axis j + diag (i+j-23) + diag (i-j) - 213 =
    excess (max (mag (i+j-23)) (mag (i-j))) (min (mag (i+j-23)) (mag (i-j))) := by
  let p := max (mag (i+j-23)) (mag (i-j))
  let q := min (mag (i+j-23)) (mag (i-j))
  obtain ⟨_,_,parity,dirs⟩ := geom i j
  have axes : mag (2*i-23)+mag (2*j-23)=2*p ∧
      corr (mag (2*i-23))+corr (mag (2*j-23))=corr (p+q)+corr (p-q) := by
    rcases dirs with ⟨h,g⟩|⟨g,h⟩ <;> rw [h,g] <;> unfold p q <;> constructor <;> ring
  have sort : adj (mag (i+j-23))+adj (mag (i-j))=adj p+adj q := by
    unfold p q
    rcases le_total (mag (i+j-23)) (mag (i-j)) with h|h
    · rw [max_eq_right h,min_eq_left h,add_comm]
    · rw [max_eq_left h,min_eq_right h]
  have hinge : adj p + adj q =
      5*p-45 + 5*max 0 (9-p) + 5*max 0 (q-9) + bump p + bump q := by
    unfold adj
    omega
  have squares : (mag (2*i-23))^2 + (mag (2*j-23))^2 =
      2*((mag (i+j-23))^2+(mag (i-j))^2) := by
    simp only [mag_sq]
    ring
  change _ = excess p q
  unfold excess
  linarith only [axis_eq i,axis_eq j,twice (i+j-23),twice (i-j),parity,axes.1,
                 axes.2,sort,hinge,squares]

theorem cover (i j : ℤ) : 213 ≤ axis i + axis j + diag (i+j-23) + diag (i-j) := by
  obtain ⟨hq,hp,_,_⟩ := geom i j
  apply sub_nonneg.mp
  rw [identity]
  exact residual _ _ hq hp

theorem sharp : axis 20 + axis 12 + diag 9 + diag 8 = 213 := by decide
#print axioms identity
#print axioms cover
#print axioms sharp
end TranslatedCover
