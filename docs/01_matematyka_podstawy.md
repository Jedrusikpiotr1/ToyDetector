# Matematyka potrzebna do ToyDetector

Notatki w formacie: **definicja → wzór → przykład liczbowy**.
Wzory są zapisane w LaTeX-u (GitHub renderuje je automatycznie).

---

## 1. Wektory

**Definicja.** Wektor w 3D to uporządkowana trójka liczb $\vec a = (a_x, a_y, a_z)$.

**Długość:** $|\vec a| = \sqrt{a_x^2 + a_y^2 + a_z^2}$

**Iloczyn skalarny** (wynik: liczba):
$$\vec a \cdot \vec b = a_x b_x + a_y b_y + a_z b_z = |\vec a||\vec b|\cos\theta$$
Jest równy 0, gdy wektory są prostopadłe.

**Iloczyn wektorowy** (wynik: wektor prostopadły do obu):
$$\vec a \times \vec b = (a_y b_z - a_z b_y,\; a_z b_x - a_x b_z,\; a_x b_y - a_y b_x)$$
Kierunek wg reguły prawej dłoni, długość $|\vec a||\vec b|\sin\theta$.

**Przykład.** $\vec a=(1,2,3)$, $\vec b=(4,5,6)$

1. $\vec a\cdot\vec b = 1\cdot4 + 2\cdot5 + 3\cdot6 = 32$
2. $\vec a\times\vec b = (2\cdot6-3\cdot5,\; 3\cdot4-1\cdot6,\; 1\cdot5-2\cdot4) = (-3, 6, -3)$
3. $|\vec a| = \sqrt{14} \approx 3{,}742$

**Do czego w projekcie:** siła Lorentza $\vec F = q\,\vec v\times\vec B$; klasa `Vec3` z metodami `dot()` i `cross()`.

---

## 2. Okrąg i parametryzacja

**Definicja.** Okrąg o promieniu $R$ i środku $(x_0,y_0)$:
$$(x-x_0)^2 + (y-y_0)^2 = R^2$$

**Parametryzacja** kątem $\varphi$:
$$x = x_0 + R\cos\varphi,\qquad y = y_0 + R\sin\varphi$$

**Przykład.** $R=2$, środek w $(0,0)$, $\varphi=60^\circ$:
$x = 2\cos 60^\circ = 1$, $y = 2\sin 60^\circ \approx 1{,}732$.
Sprawdzenie: $1^2 + 1{,}732^2 = 4 = R^2$ ✓

**Do czego:** rzut toru cząstki na płaszczyznę prostopadłą do pola magnetycznego jest okręgiem.

---

## 3. Pochodne (także wektorowe)

**Definicja.** Pochodna to chwilowa szybkość zmian:
$$f'(t) = \lim_{h\to0}\frac{f(t+h)-f(t)}{h}$$

Dla funkcji wektorowej różniczkujemy każdą składową osobno.

**Reguła łańcuchowa:** $\dfrac{d}{dt}f(g(t)) = f'(g(t))\cdot g'(t)$

**Przykład.** Ruch po okręgu: $\vec r(t) = (R\cos\omega t,\; R\sin\omega t)$

1. Prędkość: $\vec v = \dot{\vec r} = (-R\omega\sin\omega t,\; R\omega\cos\omega t)$
2. Wartość prędkości: $|\vec v| = R\omega$
3. Dla $R=2$, $\omega=3$: $|\vec v| = 6$

**Do czego:** prędkość = pochodna położenia, przyspieszenie = pochodna prędkości. Równania ruchu cząstki to równania na te pochodne.

---

## 4. Równania różniczkowe zwyczajne (ODE)

**Definicja.** Równanie, w którym niewiadomą jest funkcja, a występuje jej pochodna:
$$\frac{dy}{dt} = f(t, y),\qquad y(0)=y_0$$

**Rozwiązanie analityczne** (wzór) istnieje tylko dla prostych przypadków. W pozostałych używamy **metod numerycznych**, które liczą rozwiązanie krok po kroku z krokiem $h$.

**Metoda Eulera** (najprostsza):
$$y_{n+1} = y_n + h\,f(t_n, y_n)$$

**Przykład.** $\dfrac{dy}{dt} = -y$, $y(0)=1$. Rozwiązanie dokładne: $y = e^{-t}$.

- Krok $h=0{,}1$: $y_1 = 1 + 0{,}1\cdot(-1) = 0{,}9$
- Dokładnie: $e^{-0{,}1} = 0{,}9048$
- Błąd po jednym kroku: $\approx 0{,}005$

**RK4 (Rungego-Kutty 4. rzędu)** to ulepszenie, które dla tego samego kroku daje o kilka rzędów większą dokładność. Użyjemy go w etapie 3. Znasz je z przedmiotu o metodach numerycznych.

**Wzory RK4:**
$$k_1=f(t_n,y_n),\quad k_2=f\!\left(t_n+\tfrac h2,\,y_n+\tfrac h2k_1\right),\quad k_3=f\!\left(t_n+\tfrac h2,\,y_n+\tfrac h2k_2\right),\quad k_4=f(t_n+h,\,y_n+hk_3)$$
$$y_{n+1}=y_n+\tfrac h6\,(k_1+2k_2+2k_3+k_4)$$

---

## 5. Macierze

**Definicja.** Prostokątna tablica liczb. Macierz $m\times n$ ma $m$ wierszy i $n$ kolumn.

**Mnożenie** $C=AB$: element $c_{ij}$ to iloczyn skalarny $i$-tego wiersza $A$ z $j$-tą kolumną $B$. Wymaga: liczba kolumn $A$ = liczba wierszy $B$. **Nie jest przemienne** ($AB\neq BA$).

**Transpozycja** $A^T$: zamiana wierszy z kolumnami.
**Macierz symetryczna:** $A=A^T$.
**Odwrotna** $A^{-1}$: spełnia $AA^{-1}=I$ (macierz jednostkowa).

**Przykład.** $A=\begin{pmatrix}1&2\\3&4\end{pmatrix}$, $B=\begin{pmatrix}0&1\\1&0\end{pmatrix}$

$$AB=\begin{pmatrix}1\cdot0+2\cdot1 & 1\cdot1+2\cdot0\\ 3\cdot0+4\cdot1 & 3\cdot1+4\cdot0\end{pmatrix}=\begin{pmatrix}2&1\\4&3\end{pmatrix}$$

Macierz diagonalna: $\begin{pmatrix}2&0\\0&4\end{pmatrix}^{-1}=\begin{pmatrix}0{,}5&0\\0&0{,}25\end{pmatrix}$.

**Do czego:** w filtrze Kalmana stan toru to wektor, a jego niepewność to macierz. Cały filtr to mnożenie, transpozycja i odwracanie macierzy.

---

## 6. Rachunek prawdopodobieństwa i statystyka

**Wartość oczekiwana (średnia):** $\mu = \dfrac1N\sum x_i$

**Wariancja:** $\sigma^2 = \dfrac1N\sum (x_i-\mu)^2$ (miara rozrzutu)
**Odchylenie standardowe:** $\sigma=\sqrt{\sigma^2}$ (w tych samych jednostkach co dane)

**Przykład.** Dane: 2, 4, 4, 4, 5, 5, 7, 9

1. $\mu = 40/8 = 5$
2. $\sigma^2 = (9+1+1+1+0+0+4+16)/8 = 32/8 = 4$
3. $\sigma = 2$

**Rozkład normalny (Gaussa)** $\mathcal N(\mu,\sigma^2)$: kształt dzwonu. W przedziale:
- $\mu\pm1\sigma$ jest ok. **68%** wyników,
- $\mu\pm2\sigma$ ok. **95%**,
- $\mu\pm3\sigma$ ok. **99,7%**.

**Wariancja sumy niezależnych zmiennych:** wariancje się dodają, odchylenia nie.
Przykład: $\sigma_1=3$, $\sigma_2=4$ ⟹ $\sigma=\sqrt{9+16}=5$ (a nie 7).

**Do czego:** rozmycie trafień w detektorze to szum gaussowski, a rozpraszanie wielokrotne też ma rozkład (w przybliżeniu) normalny.

---

## 7. Kowariancja i macierz kowariancji

**Kowariancja** dwóch wielkości $x,y$ (wersja z próby, dzielenie przez $N-1$):
$$\mathrm{cov}(x,y)=\frac{1}{N-1}\sum (x_i-\bar x)(y_i-\bar y)$$

- $>0$: gdy $x$ rośnie, $y$ zwykle też,
- $<0$: odwrotnie,
- $=0$: brak liniowej zależności.

**Współczynnik korelacji:** $\rho=\dfrac{\mathrm{cov}(x,y)}{\sigma_x\sigma_y}\in[-1,1]$

**Macierz kowariancji** wektora $(x,y)$:
$$\Sigma=\begin{pmatrix}\sigma_x^2 & \mathrm{cov}(x,y)\\ \mathrm{cov}(x,y) & \sigma_y^2\end{pmatrix}$$
Jest symetryczna, a na przekątnej ma wariancje.

**Przykład.** $x=(1,2,3)$, $y=(2,4,6)$, średnie: $\bar x=2$, $\bar y=4$

- $\sigma_x^2=(1+0+1)/2=1$, $\sigma_y^2=(4+0+4)/2=4$
- $\mathrm{cov}=((-1)(-2)+0+(1)(2))/2=2$
- $\rho=2/(1\cdot2)=1$ (pełna zależność liniowa)
- $\Sigma=\begin{pmatrix}1&2\\2&4\end{pmatrix}$

**Do czego:** w filtrze Kalmana macierz $P$ to macierz kowariancji błędu stanu toru: mówi, jak bardzo ufamy każdemu parametrowi i jak są ze sobą skorelowane.

---

## 8. Metoda najmniejszych kwadratów (LSQ)

**Idea.** Mamy punkty pomiarowe i model (np. prosta $y=ax+b$). Szukamy parametrów, które minimalizują sumę kwadratów odchyłek:
$$S(a,b)=\sum_i\big(y_i-(ax_i+b)\big)^2\to\min$$

**Wzory dla prostej:**
$$a=\frac{\sum(x_i-\bar x)(y_i-\bar y)}{\sum(x_i-\bar x)^2},\qquad b=\bar y-a\bar x$$

**Przykład.** Punkty $(0,1),(1,2),(2,2),(3,4)$

1. $\bar x=1{,}5$, $\bar y=2{,}25$
2. $\sum(x_i-\bar x)(y_i-\bar y)=4{,}5$, $\sum(x_i-\bar x)^2=5$
3. $a=4{,}5/5=0{,}9$
4. $b=2{,}25-0{,}9\cdot1{,}5=0{,}9$
5. Prosta: $y=0{,}9x+0{,}9$

**Do czego:** etap 5, czyli dopasowanie okręgu i prostej do trafień w detektorze, żeby odzyskać pęd cząstki.
