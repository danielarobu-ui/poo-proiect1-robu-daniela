# Folosirea asistentului AI

## Cele mai importante 5 prompturi adresate
1. **Explicarea conceptelor de bază (moștenire, get/set, static, virtual):** Am folosit răspunsul pentru a clarifica diferența dintre getter (returnează valoarea) și setter (modifică cu validare), rolul cuvântului cheie `virtual` și faptul că un membru `static` este comun tuturor obiectelor clasei.
2. **Structurarea claselor pentru tema Cinematograf:** Am folosit arhitectura cu clasa de bază `Bilet`, clasele derivate `BiletStandard` și `BiletVIP` și clasa `Cinema` care gestionează un `vector<Bilet*>`.
3. **Simplificarea codului fără `algorithm`, `transform` și operatorul `? :`:** Am înlocuit funcțiile avansate cu o funcție proprie bazată pe `for` și `if/else` simple, ca să înțeleg și să pot explica fiecare linie.
4. **Implementarea căutării parțiale și a fișierelor `date.in` / `raport.out`:** Am folosit logica pentru căutarea unui subșir în numele filmului (ignorând literele mari/mici) și salvarea raportului în `raport.out`.
5. **Generarea documentației (`README.md`, `.gitignore`, planul de commit-uri):** Am folosit structura propusă pentru a organiza corect repository-ul GitHub.

## O greșeală sau soluție nepotrivită corectată
La început, AI-ul a propus atributul `accesLounge` pentru `BiletVIP` și a folosit `transform(s.begin(), s.end(), ...)` și `double` cu operatorul `? :`. Am observat că acestea fac codul mai greu de înțeles și de explicat pentru nivelul meu, așa că i-am cerut să le înlocuiască cu nume clare în română (`includePopcorn`, `taxaVIP`), tipul `float`, `for` și `if/else` clasic.

## Ce am învățat lucrând cu asistentul AI
Am învățat că atunci când îi explici AI-ului pas cu pas ce nu înțelegi și îl pui să simplifice codul pe stilul tău, îți clarifici mult mai bine conceptele de POO (clase, moștenire, constructori, redefinire) și ajungi să stăpânești cu adevărat proiectul.
