# projekt_informatyka_2026_27
Autor: Wiktor Kaczorowski
Laboratorium Informatyki 2026/7
Update
# Arkanoid (C++ / SFML 3.1.0)

Klasyczny klon Arkanoida napisany w C++ z użyciem biblioteki **SFML 3.1.0**, podzielony na osobne moduły (menu, logika gry, paletka, piłka, bloki oraz zapis/odczyt stanu do pliku)[cite: 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24].

## Co jest w projekcie

* **Menu (`menu.h`, `menu.cpp`)** – nawigacja po opcjach: *Nowa gra*, *Wczytaj grę*, *Wyniki*, *Wyjście*[cite: 12, 13, 14].
* **Gra (`game.h`, `game.cpp`)** – pętla aktualizacji i rysowania, siatka bloków (6 kolumn × 7 wierszy, różne wartości HP/kolory), obsługa wygranej i przegranej[cite: 12, 15, 16, 18, 24].
* **Obiekty gry (`paletka.h/.cpp`, `pilka.h/.cpp`, `stone.h/.cpp`)** – ruch paletki z ograniczeniem do krawędzi, odbicia piłki od ścian, paletki i bloków[cite: 15, 18, 20, 21, 22, 23, 24].
* **Zapis i odczyt (`gamestate.h`, `gamestate.cpp`)** – zapisywanie i wczytywanie pozycji paletki, piłki oraz stanu bloków do pliku `zapis.txt`[cite: 12, 17, 19].

## Jak się gra

### Menu główne
* **Strzałka w górę / w dół** – wybór pozycji[cite: 12, 13].
* **Enter** – zatwierdzenie wyboru[cite: 12, 13].

### W trakcie rozgrywki
* **A / D** lub **Strzałka w lewo / w prawo** – ruch paletką[cite: 15].
* **F5** – zapisanie stanu gry do `zapis.txt`[cite: 12, 19].
* **Esc** – powrót do menu[cite: 12].

Cel jest prosty: odbijać piłkę tak, żeby rozbić wszystkie bloki i nie dopuścić, by spadła pod paletkę[cite: 15, 22].

## Wymagania i uruchamianie (Windows / MinGW)

1. Zainstalowany **SFML 3.1.0** (w przykładzie poniżej ścieżka to `C:\SFML-3.1.0`)[cite: 11, 25].
2. Plik czcionki **`arial.ttf`** wrzucony obok pliku wykonywalnego (jeśli brak, menu próbuje też ścieżek systemowych)[cite: 13].
3. Pliki `.dll` z SFML 3.1.0 (zgodne z używanym kompilatorem) obok `.exe`[cite: 11, 25].

Kompilacja i linkowanie w PowerShellu:

```powershell
g++ -c main.cpp -I"C:\SFML-3.1.0\include"
g++ -c game.cpp -I"C:\SFML-3.1.0\include"
g++ -c paletka.cpp -I"C:\SFML-3.1.0\include"
g++ -c stone.cpp -I"C:\SFML-3.1.0\include"
g++ -c pilka.cpp -I"C:\SFML-3.1.0\include"
g++ -c menu.cpp -I"C:\SFML-3.1.0\include"
g++ -c gamestate.cpp -I"C:\SFML-3.1.0\include"

g++ main.o game.o paletka.o pilka.o stone.o menu.o gamestate.o -o sfml-app.exe -L"C:\SFML-3.1.0\lib" -lsfml-graphics -lsfml-window -lsfml-system
.\sfml-app.exe
```[cite: 11, 25]

*(Możesz też użyć skryptu `run.bat`, jeśli masz w nim skonfigurowane wywołania `g++`.)*[cite: 11, 25]

## Uwagi / znane rzeczy
* Rozdzielczość i układ bloków są zebrane w przestrzeni nazw `config` (`800x600`)[cite: 12, 18].
* Ekran *Wyniki* w menu jest na razie uproszczony (komunikat w konsoli + powrót `Esc`)[cite: 12].
