# Filtr Kalmana

Format: **idea → równania → przykład liczbowy → zastosowanie w ToyDetector**.

---

## 1. Idea

Filtr Kalmana to **rekurencyjny estymator**: z szumnych pomiarów, przychodzących jeden po drugim, wyznacza najlepsze oszacowanie stanu układu razem z jego niepewnością.

W każdym kroku robi dwie rzeczy:

1. **Predykcja:** na podstawie modelu ruchu przewiduje, gdzie układ będzie w następnym kroku (niepewność rośnie).
2. **Aktualizacja:** porównuje predykcję z nowym pomiarem i łączy oba, ważąc je ich niepewnościami (niepewność maleje).

**Intuicja:** im bardziej ufamy pomiarowi (mała wariancja pomiaru), tym bardziej przesuwamy oszacowanie w jego stronę. Im bardziej ufamy predykcji, tym mniej.

---

## 2. Oznaczenia

| Symbol | Znaczenie |
|--------|-----------|
| $\mathbf x$ | wektor stanu (np. położenie i nachylenie toru) |
| $P$ | macierz kowariancji stanu (niepewność oszacowania) |
| $F$ | macierz przejścia: jak stan zmienia się między krokami |
| $Q$ | macierz kowariancji szumu procesu (np. rozpraszanie wielokrotne) |
| $\mathbf z$ | wektor pomiaru |
| $H$ | macierz pomiaru: które składowe stanu mierzymy |
| $R$ | macierz kowariancji szumu pomiaru (rozdzielczość detektora) |
| $K$ | wzmocnienie Kalmana (ile ufamy pomiarowi) |
| $^-$ | wartość przed aktualizacją (po predykcji) |

---

## 3. Równania

**Predykcja:**
$$\mathbf x^- = F\,\mathbf x,\qquad P^- = F\,P\,F^T + Q$$

**Aktualizacja:**
$$\mathbf y = \mathbf z - H\,\mathbf x^-\qquad\text{(residuum: pomiar minus predykcja)}$$
$$S = H\,P^-\,H^T + R\qquad\text{(niepewność residuum)}$$
$$K = P^-\,H^T\,S^{-1}$$
$$\mathbf x = \mathbf x^- + K\,\mathbf y,\qquad P=(I-KH)\,P^-$$

---

## 4. Przykład 1D: estymacja stałej wartości

Mierzymy wielkość o nieznanej wartości (prawdziwa ok. 10). Model: wartość się nie zmienia, więc $F=1$, $Q=0$, $H=1$.

- Start: $x_0=0$, $P_0=100$ (bardzo niepewny start)
- Szum pomiaru: $R=4$ ($\sigma=2$)
- Pomiary: $z_1=11,\; z_2=9,\; z_3=10{,}5$

W jednym wymiarze: $K=\dfrac{P}{P+R}$, $x\leftarrow x+K(z-x)$, $P\leftarrow(1-K)P$.

| Krok | $K$ | $x$ | $P$ |
|------|-----|-----|-----|
| start | – | 0 | 100 |
| 1 ($z=11$) | $100/104=0{,}9615$ | $0+0{,}9615\cdot11=10{,}577$ | $0{,}0385\cdot100=3{,}846$ |
| 2 ($z=9$) | $3{,}846/7{,}846=0{,}4902$ | $10{,}577+0{,}4902\cdot(9-10{,}577)=9{,}804$ | $1{,}961$ |
| 3 ($z=10{,}5$) | $1{,}961/5{,}961=0{,}3289$ | $9{,}804+0{,}3289\cdot(10{,}5-9{,}804)=10{,}033$ | $1{,}316$ |

**Obserwacje:**
1. Przy pierwszym pomiarze $K\approx1$: start był tak niepewny, że prawie w całości wierzymy pomiarowi.
2. Z każdym pomiarem $K$ maleje, bo estymata jest coraz pewniejsza i pojedynczy pomiar zmienia ją coraz mniej.
3. Niepewność $P$ spada z 100 do 1,3 (odchylenie $\sigma\approx1{,}15$, mniej niż $\sigma=2$ pojedynczego pomiaru).
4. Dla $Q=0$ filtr daje dokładnie średnią ważoną pomiarów.

---

## 5. Przykład 2D: położenie i nachylenie

Stan: $\mathbf x=(y,\,s)^T$ – położenie $y$ i nachylenie $s$ (prosta, tor bez zakrzywienia). Detektor mierzy tylko położenie $y$. Odległość do następnej warstwy: $d=2$.

$$F=\begin{pmatrix}1&2\\0&1\end{pmatrix},\quad H=\begin{pmatrix}1&0\end{pmatrix},\quad R=1,\quad Q=0\ (\text{dla uproszczenia})$$

Stan początkowy: $\mathbf x=(3,\,1)^T$, $P=\begin{pmatrix}4&0\\0&1\end{pmatrix}$, pomiar: $z=5{,}9$.

**Predykcja:**

1. $\mathbf x^-=F\mathbf x=(3+2\cdot1,\,1)^T=(5,\,1)^T$
2. $P^-=FPF^T=\begin{pmatrix}8&2\\2&1\end{pmatrix}$

   Wariancja położenia wzrosła z 4 do 8, bo niepewność nachylenia „rozlała się" na położenie, a pojawiła się korelacja (2).

**Aktualizacja:**

3. Residuum: $y=5{,}9-5=0{,}9$
4. $S=8+1=9$
5. $K=P^-H^T/S=\left(\tfrac89,\;\tfrac29\right)^T=(0{,}889,\;0{,}222)^T$
6. $\mathbf x=(5+0{,}889\cdot0{,}9,\;1+0{,}222\cdot0{,}9)^T=(5{,}8,\;1{,}2)^T$
7. $P=(I-KH)P^-=\begin{pmatrix}0{,}889&0{,}222\\0{,}222&0{,}556\end{pmatrix}$

**Wniosek:** mierzyliśmy tylko położenie, a filtr poprawił też **nachylenie** (z 1 na 1,2) – dzięki korelacji w macierzy $P$. To najważniejsza własność filtru w śledzeniu torów.

---

## 6. Zastosowanie w ToyDetector (etap 6)

| Element filtru | W naszym projekcie |
|----------------|--------------------|
| stan $\mathbf x$ | parametry toru: np. $(x, y, \tan\lambda, \varphi, q/p)$ |
| krok | kolejna warstwa detektora |
| predykcja $F$ | propagacja toru do następnej warstwy (helisa w polu $B$) |
| szum procesu $Q$ | rozpraszanie wielokrotne z wzoru Highlanda ($\theta_0$) |
| pomiar $\mathbf z$ | trafienie w warstwie |
| szum pomiaru $R$ | rozdzielczość detektora (rozmycie gaussowskie) |
| macierz $H$ | wybiera z wektora stanu mierzone współrzędne |

**Przebieg:** startujemy z grubego oszacowania (np. z trzech pierwszych trafień), potem w pętli po warstwach: predykcja, aktualizacja. Na końcu dostajemy parametry toru, w tym pęd $p$, oraz macierz kowariancji z jego niepewnością.

**Wygładzanie (smoother):** filtr przechodzi warstwy tylko „do przodu", więc pierwsze punkty toru są oszacowane gorzej. Przejście wstecz (smoother) poprawia oszacowanie w każdym punkcie, korzystając z wszystkich trafień. To opcjonalne rozszerzenie.

---

## 7. Walidacja: rozkłady „pull"

**Definicja:**
$$\text{pull}=\frac{x_{\text{rec}}-x_{\text{true}}}{\sigma_{\text{rec}}}$$

Jeśli filtr jest poprawny (dobrze dobrane $Q$, $R$), pull ma rozkład normalny $\mathcal N(0,1)$:

- **średnia $\approx0$:** brak obciążenia,
- **odchylenie $\approx1$:** niepewność $\sigma_{\text{rec}}$ jest wyznaczona uczciwie.

Interpretacja odstępstw:

| Obserwacja | Znaczenie |
|-----------|-----------|
| $\sigma_{\text{pull}}>1$ | niepewność niedoszacowana (np. za małe $Q$ albo $R$) |
| $\sigma_{\text{pull}}<1$ | niepewność przeszacowana |
| średnia $\neq0$ | błąd systematyczny (np. zły model propagacji) |

To standardowy test jakości rekonstrukcji w fizyce cząstek, więc warto go pokazać w README.

---

## 8. Najczęstsze błędy

1. Pomylenie $R$ (szum pomiaru) z $Q$ (szum procesu).
2. Brak symetryzacji $P$ po aktualizacji (błędy zaokrągleń psują symetrię). Stosuje się wersję Josepha: $P=(I-KH)P^-(I-KH)^T+KRK^T$.
3. Odwracanie $S$ wprost. Lepiej rozwiązać układ równań (np. `solve`), a w 1D to zwykłe dzielenie.
4. Zły znak lub jednostki przy ładunku $q$ i polu $B$.
