# Fizyka potrzebna do ToyDetector

Format: **definicja → wzór → przykład liczbowy**.

---

## 1. Pęd i II zasada Newtona

**Pęd:** $\vec p = m\vec v$ (nierelatywistycznie)
**II zasada:** $\vec F = \dfrac{d\vec p}{dt}$ (siła to szybkość zmian pędu)

**Przykład.** $m=2$ kg, $v=3$ m/s ⟹ $p=6$ kg·m/s.

W fizyce cząstek zawsze używamy pędu (a nie prędkości), bo cząstki są szybkie, a pęd jest wielkością mierzoną w detektorze.

---

## 2. Pole magnetyczne

**Jednostka:** tesla (T).

| Wielkość | Pole |
|----------|------|
| Pole Ziemi | ok. $5\cdot10^{-5}$ T |
| Magnes neodymowy | ok. 1 T |
| Solenoid detektora CMS (CERN) | ok. 3,8 T |

Pole magnetyczne ma **kierunek**: opisujemy je wektorem $\vec B$. W detektorach pole jest zwykle skierowane wzdłuż osi wiązki (oś $z$).

---

## 3. Siła Lorentza

**Definicja.** Siła działająca na ładunek $q$ poruszający się z prędkością $\vec v$ w polu magnetycznym $\vec B$:
$$\vec F = q\,\vec v\times\vec B$$

**Własności:**
1. Siła jest **prostopadła** do $\vec v$ i do $\vec B$.
2. Dlatego **nie wykonuje pracy**: nie zmienia wartości prędkości (ani $|\vec p|$), tylko jej kierunek.
3. Wartość: $F=|q|vB\sin\theta$. Dla $\vec v\perp\vec B$: $F=|q|vB$.
4. Zmiana znaku ładunku odwraca kierunek zakrzywienia toru (tak rozróżnia się cząstki i antycząstki).

**Przykład.** Elektron/proton: $|q|=1{,}602\cdot10^{-19}$ C, $v=10^6$ m/s, $B=1$ T, $\vec v\perp\vec B$:
$$F=1{,}602\cdot10^{-19}\cdot10^{6}\cdot1=1{,}602\cdot10^{-13}\ \text{N}$$

---

## 4. Ruch po okręgu i wzór na promień toru

**Siła dośrodkowa:** $F=\dfrac{mv^2}{R}=\dfrac{pv}{R}$

W polu magnetycznym ($\vec v\perp\vec B$) rolę siły dośrodkowej pełni siła Lorentza:
$$|q|vB=\frac{pv}{R}\quad\Longrightarrow\quad \boxed{R=\frac{p}{|q|B}}$$

**Wersja do praktycznego użycia** (dla $|q|=e$, pęd w GeV/c, pole w T, promień w m):
$$\boxed{R\,[\mathrm{m}]=\frac{p\,[\mathrm{GeV}/c]}{0{,}2998\cdot B\,[\mathrm{T}]}}\qquad\text{równoważnie}\quad p=0{,}2998\,B\,R$$

(Stała 0,2998 to $c/10^9$ w jednostkach m/s, czyli po prostu przeliczenie jednostek.)

**Przykłady:**

| $p$ [GeV/c] | $B$ [T] | $R$ [m] |
|-------------|---------|---------|
| 1 | 2 | 1,67 |
| 10 | 3,8 | 8,78 |
| 0,5 | 3,8 | 0,44 |

**Wniosek:** im większy pęd, tym mniej zakrzywiony tor. Z zakrzywienia mierzymy pęd. Cząstki o małym pędzie zawijają się ciasno, a o dużym lecą niemal prosto, więc trudniej je zmierzyć dokładnie.

---

## 5. Tor spiralny (helisa)

Cząstka ma zwykle też składową pędu **wzdłuż** pola ($p_z$). Ruch to złożenie:
- okręgu w płaszczyźnie $xy$ (prostopadłej do $\vec B$),
- ruchu jednostajnego wzdłuż $z$.

**Rozkład pędu** (kąt $\lambda$ = kąt nachylenia toru do płaszczyzny $xy$):
$$p_T=p\cos\lambda,\qquad p_z=p\sin\lambda,\qquad \tan\lambda=\frac{p_z}{p_T}$$

Promień okręgu zależy tylko od pędu poprzecznego:
$$R=\frac{p_T}{0{,}2998\,B}$$

**Przykład.** $p=5$ GeV/c, $\lambda=30^\circ$, $B=2$ T

1. $p_T=5\cos30^\circ=4{,}330$ GeV/c
2. $p_z=5\sin30^\circ=2{,}5$ GeV/c
3. $R=4{,}330/(0{,}2998\cdot2)=7{,}22$ m

**Parametryzacja:** $x=x_0+R\cos\varphi$, $y=y_0+R\sin\varphi$, $z=z_0+R\tan\lambda\cdot\varphi$ (znak kąta zależy od ładunku).

---

## 6. Jednostki fizyki cząstek i relatywistyka

**Elektronowolt:** 1 eV = energia elektronu przyspieszonego napięciem 1 V.
$1\ \mathrm{GeV}=10^9$ eV $=1{,}602\cdot10^{-10}$ J.

**Jednostki naturalne** ($c=1$): energię, pęd i masę podajemy w tych samych jednostkach, odpowiednio GeV, GeV/c, GeV/$c^2$ (w kodzie zapisujemy po prostu GeV).

**Związek relatywistyczny:**
$$E^2=p^2+m^2,\qquad \beta=\frac pE,\qquad \gamma=\frac Em$$

**Masy typowych cząstek:**

| Cząstka | Masa [GeV] |
|---------|-----------|
| elektron | 0,000511 |
| mion | 0,1057 |
| pion naładowany | 0,1396 |
| proton | 0,938 |

**Przykład.** Proton, $p=1$ GeV/c

1. $E=\sqrt{1^2+0{,}938^2}=1{,}371$ GeV
2. $\gamma=1{,}371/0{,}938=1{,}462$
3. $\beta=1/1{,}371=0{,}729$

Dla $p\gg m$ jest $\beta\approx1$ (cząstka porusza się niemal z prędkością światła).

---

## 7. Oddziaływanie z materią (rozpraszanie wielokrotne)

Cząstka przechodząca przez warstwę materiału (warstwy czujnika) doznaje wielu małych odchyleń od Coulombowskiego oddziaływania z jądrami. Efekt netto: **losowa zmiana kierunku**, w przybliżeniu o rozkładzie normalnym.

**Wzór Highlanda** (odchylenie standardowe kąta rzutowanego na płaszczyznę):
$$\theta_0=\frac{13{,}6\ \mathrm{MeV}}{\beta c\,p}\;|z|\sqrt{\frac{x}{X_0}}\left[1+0{,}038\ln\frac{x}{X_0}\right]$$

- $p$ w MeV/c, $z$ – ładunek cząstki (w jednostkach $e$),
- $x$ – grubość materiału, $X_0$ – **długość radiacyjna** materiału (stała materiałowa; dla krzemu $X_0\approx9{,}4$ cm),
- $x/X_0$ – grubość wyrażona w długościach radiacyjnych.

**Przykład.** Mion, $p=1$ GeV/c, $z=1$, warstwa o grubości $x/X_0=0{,}01$ (dla krzemu ok. 0,94 mm)

1. $\beta=0{,}9945$
2. $\sqrt{0{,}01}=0{,}1$
3. Poprawka: $1+0{,}038\ln0{,}01=1+0{,}038\cdot(-4{,}605)=0{,}825$
4. $\theta_0=\dfrac{13{,}6}{0{,}9945\cdot1000}\cdot0{,}1\cdot0{,}825\approx1{,}13\cdot10^{-3}$ rad $\approx1{,}1$ mrad

**Wnioski:**
- im mniejszy pęd, tym **większe** rozpraszanie ($\theta_0\propto1/p$),
- im grubsza warstwa, tym większe ($\propto\sqrt{x/X_0}$).

To dlatego rekonstrukcja torów o małym pędzie jest gorsza i dlatego w filtrze Kalmana uwzględniamy **szum procesu** (etap 6).

**Straty energii (informacyjnie):** cząstka naładowana traci też energię na jonizacji (wzór Bethego-Blocha). Dla cząstek minimalnie jonizujących to ok. 2 MeV na g/cm² materiału. W naszym uproszczonym modelu można ją na początku pominąć.

---

## Słowniczek symboli

| Symbol | Znaczenie |
|--------|-----------|
| $p$, $p_T$, $p_z$ | pęd całkowity, poprzeczny, podłużny |
| $B$ | indukcja pola magnetycznego [T] |
| $R$ | promień krzywizny toru [m] |
| $q$, $z$ | ładunek (w C, w jednostkach $e$) |
| $\lambda$ | kąt nachylenia toru do płaszczyzny $xy$ |
| $\varphi$ | kąt w płaszczyźnie $xy$ |
| $\beta,\gamma$ | prędkość względna $v/c$, czynnik Lorentza |
| $X_0$ | długość radiacyjna materiału |
| $\theta_0$ | odchylenie standardowe kąta rozpraszania |
| $\Sigma$, $P$ | macierz kowariancji |
