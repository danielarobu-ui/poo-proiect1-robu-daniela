# Proiect POO - Gestionare Cinematograf

## Descrierea temei
Aplicație în C++ pentru gestionarea biletelor unui cinematograf. Programul permite afișarea, adăugarea, căutarea parțială după numele filmului, modificarea prețului, ștergerea biletelor, calculul statisticilor și salvarea unui raport în fișierul `raport.out`.

## Clase și relații
- **`Bilet`** (clasa de bază): conține datele comune (`id`, `film`, `sala`, `loc`, `pretBaza`), membrul static `nrTotalBilete`, constructori (implicit, cu parametri, de copiere), destructor virtual, getteri/setteri cu validări și metoda supraîncărcată `aplicaDiscount`.
- **`BiletStandard`** (moștenește public `Bilet`): adaugă atributul `areReducereStudent` și redefinește `calculeazaPretFinal()` și `afiseaza()`.
- **`BiletVIP`** (moștenește public `Bilet`): adaugă atributele `includePopcorn` și `taxaVIP` și redefinește `calculeazaPretFinal()` și `afiseaza()`.
- **`Cinema`** (clasa de gestionare): conține un `vector<Bilet*>` și metodele pentru citirea din `date.in`, meniu, căutare, statistici și scriere în `raport.out`.

## Compilare și rulare
Programul se poate rula direct din Code::Blocks sau din terminal:
g++ main.cpp -o cinema
./cinema

## Exemplu de rulare
Au fost incarcate 6 bilete din 'date.in'.
Alege optiunea: 3
Introdu numele (sau o parte din numele) filmului: inter
[ID: 101] Interstellar | Sala 1, Loc A4 | Pret baza: 30 lei | Tip: Standard | Student: DA (-20%) | Pret FINAL: 24 lei
[ID: 103] Interstellar | Sala 1, Loc V1 | Pret baza: 40 lei | Tip: VIP | Popcorn: DA (+10 lei) | Taxa VIP: +15 lei | Pret FINAL: 65 lei
