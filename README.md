# Algoritmi i Petersonit për sinkronizimin e proceseve

Ky program në gjuhën C tregon se si dy procese mund të përditësojnë të njëjtin numërues pa humbur përditësime. Procesi prind dhe procesi fëmijë kryejnë nga 100 000 përsëritje. Në çdo përsëritje, procesi e rrit numëruesin me një. Vlera përfundimtare e pritur është **200 000**.

## Kërkesat

Përdor një terminal Linux me një version të GCC-së që mbështet standardin C11. Në Windows mund të përdorësh Ubuntu përmes WSL-së. Funksionet `fork()` dhe `mmap()` kërkojnë një mjedis të ngjashëm me Unix-in.

## Mjetet e nevojshme

Në Ubuntu ose Debian, nëse të mungojnë mjetet e nevojshme, bëj `install` të paketës `build-essential` me komandat e mëposhtme.

```bash
sudo apt update
sudo apt install build-essential
```

## Përgatitja e programit për ekzekutim

Për t’i bërë `compile` programit, hap terminalin në dosjen ku ndodhet skedari [peterson.c](peterson.c) dhe ekzekuto komandën e mëposhtme.

```bash
gcc -std=c11 -Wall -Wextra -O2 peterson.c -o peterson
```

## Ekzekutimi

Ekzekuto programin me dhe pa algoritmin e Petersonit dhe krahaso rezultatet.

| Komanda | Mënyra e ekzekutimit | Rezultati i pritur |
| --- | --- | --- |
| `./peterson` | Me algoritmin e Petersonit | Numëruesi arrin vlerën 200 000. |
| `./peterson --without` | Pa përjashtim të ndërsjellë | Vlera përfundimtare mund të jetë më e vogël se 200 000. |

Me komandën `./peterson`, programi duhet të shfaqë këtë rezultat.

```text
Expected: 200000
Actual: 200000
```

Me opsionin `--without`, rezultati varet nga mënyra se si sistemi operativ planifikon ekzekutimin e dy proceseve. Provoje disa herë. Edhe nëse numëruesi arrin vlerën 200 000 në një ekzekutim, në ekzekutime të tjera mund të humbasin disa përditësime.

## Pse mund të humbasin përditësimet?

Për ta rritur numëruesin me një, secili proces kryen dy veprime atomike të veçanta. Fillimisht lexon vlerën e numëruesit, pastaj shkruan vlerën e lexuar të rritur me një.

Për shembull, nëse të dy proceset lexojnë vlerën 42 para se ndonjëri prej tyre të shkruajë vlerën e re, të dy shkruajnë 43. Numëruesi përfundon në 43 në vend të 44. Kështu humbet një përditësim.

## Si e mbron algoritmi i Petersonit numëruesin?

Para se të thërrasë funksionin `fork()`, programi përdor `mmap()` me opsionin `MAP_SHARED` për të krijuar një zonë të përbashkët të memories. Në këtë zonë ruhen numëruesi, dy treguesit `flag[0]` dhe `flag[1]`, si dhe ndryshorja `turn`. Pas thirrjes së `fork()`, procesi prind (0) dhe procesi fëmijë (1) kanë qasje në të njëjtat të dhëna.

1. Në funksionin `enter_region()`, procesi vendos `flag[i]` në `true` për të sinjalizuar se dëshiron të hyjë në seksionin kritik. Më pas, me `turn`, i jep përparësi procesit tjetër.
2. Për sa kohë që procesi tjetër dëshiron të hyjë në seksionin kritik dhe ka përparësi, procesi i parë kontrollon vazhdimisht këto dy kushte. Kjo quhet **pritje aktive**.
3. Vetëm një proces në të njëjtën kohë mund të hyjë në seksionin kritik, ku lexon dhe përditëson numëruesin. Kjo quhet **përjashtim i ndërsjellë**.
4. Në funksionin `leave_region()`, procesi vendos `flag[i]` në `false` për të sinjalizuar se ka dalë nga seksioni kritik.

Pasi përfundon ciklin e vet, procesi prind përdor `waitpid()` për të pritur përfundimin e procesit fëmijë. Më pas shfaq vlerën e pritur dhe vlerën faktike të numëruesit dhe liron zonën e memories me `munmap()`.

Programi kontrollon nëse platforma mbështet veprime atomike pa kyçje për të gjitha ndryshoret e përbashkëta. Nëse ky kusht nuk plotësohet, programi shfaq mesazhin `Lock-free atomics required.` dhe ndërpret ekzekutimin.
