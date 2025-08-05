# Tank trouble

## O igri

ovo je kopija Tank trouble (top down 2d shooter) igrice.
Igra ima dva game moda:

singleplayer 

	gdje igrac igra sam sa metom koja se ponovno stvori na random mjestu nakon 
	unistenja ili ako igrac slucajno unisti sebe takoder se ponovno stvara
	na nekom random mjestu.
	igrac dobiva bod za unistenje mete ili gubi pri unistavanju sebe.

multiplayer

	mod za dva igraca. Igraci na pocetku igre biraju jedan od tri ponudena tenka 
	koja imaju razlicite karakteristike.
	
Oba game moda igraju se bez ogranicenja, bodovi su zapisani na vrhu ekrana. Runde se mogu prekinuti sa tipkom tab.
dostupne su dvije map koje izmjenjuju random.

## Instalacija 

mozete klonirati rep sa "git clone https://gitlab.com/m_g_oop/oop-projekt-code.git".

u novom projektu otvorite ove datoteke i pokrenite ih sa ctrl+ F5
Prije kompajliranja programa trebate imati na racunalu i ukljuciti u projekt SDL2 biblioteke

	SDL2: https://github.com/libsdl-org/SDL/releases/tag/release-2.30.11 (SDL2-devel-2.30.11-VC.zip za visula studio)
	SDL_image: https://github.com/libsdl-org/SDL_image/releases/tag/release-2.8.2
	SDL_TTF: https://github.com/libsdl-org/SDL_ttf/releases/tag/release-2.22.0
	

Imate i gotovi exe file (git clone https://gitlab.com/m_g_oop/oop-projekt.git)
za gotovi exe file Igra se pali na "Tank trouble.exe"

planirana je bila i linux verzija ali zbog manjka vremena i problema sa kompajlom
SDL2_image na linuxu i windows.h biblioteke nisam je stigao na vrijeme napraviti

## Kontrole

	player 1:

	w = naprijde 
	s = nazad
	a = rotacija u ljevo
	d = rotacija u desno
	space = pucanje

	
	player 2:

	↑ = naprijde 
	↓ = nazad
	← = rotacija u ljevo
	→ = rotacija u desno
	num0 ili backspace = pucanje (u slucaju da na laptopu nema num0)


	tab = izlazak iz runde u main menu
	esc = izlaza

## Najveci Problemi na koje sam naisao

	1. implementacija i prilagodavanje delta time-a

	2. implementacija odbijanja metka pod svakim kutom za vertikalni i horizontalni zid

	3. implementacija funkcije za pucanje i modificirana verzija za pucanje 3 metka od jednom za posebnu klasu

## Moguca poboljsanja

	1. dodati power-ups

	2. nove mape

	3. novi game modovi

	4. ispravljanje bugova

	5. dodatne texture i detaljnija mapa

## Poznati bugovi

	1. Ako rezolucija nevalja na F5 se moze promjenit sa stretched fullscreen na nativ 1920x1080 (moguce samo u glavnom izborniku)za povratak na strecthed full screen pritisnite tipku F6 (moguce samo u glavnom izborniku)

	2. rotacija nije precizna(pod nekim kutovima tenk izgleda koda neide gdje gleda)

	3. metak se zna probit kroz zid ponekad

	4. zvuk se ponekad neaktivira kad treba

	5. na nekim racunalima kretnja je malo otezana, npr. teze je skretati lijevo i desno dok se krece naprijed ili nazad

	6. kada unistite tenk, ekran se zamrzne da bi naglasilo unistavanje, tada se dodjeljuju bodovi i brisu preostali meci u pokretu, ako  se pokusate kretati tokom toga izgledat ce koda ste se teleportirali na drugo mjesto, a ako pucate metak moze izaci izvan mape sto ce uzrokovati da ispalite onoliko metaka manje koliko je izvan mape (a nece te znati zasto ste ispalili malo metaka, nakon odredenog vremena vratit ce se sve u normalu).