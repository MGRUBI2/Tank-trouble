#include "Header.h"

int screen_width =  1920;
int screen_height = 1080;

SDL_Window* window;
SDL_Renderer* renderer;
SDL_Texture* texture_exp;
SDL_Texture* texture_wall,* score_board;
SDL_Surface* text_surf;
TTF_Font* font;

void map_1(std::vector<Wall>& wallVec) {
	Wall wall;
	wallVec.push_back(wall);
	wallVec.back().setPozLWV(348,180);

	wallVec.push_back(wall);
	wallVec.back().setPozMWV(348, 880);

	wallVec.push_back(wall);
	wallVec.back().setPozLWH(348, 280);

	wallVec.push_back(wall);
	wallVec.back().setPozLWV(1360, 180);

	wallVec.push_back(wall);
	wallVec.back().setPozLWH(1610, 180);

	wallVec.push_back(wall);
	wallVec.back().setPozMWV(829, 180);

	wallVec.push_back(wall);
	wallVec.back().setPozMWV(829, 520);

	wallVec.push_back(wall);
	wallVec.back().setPozMWV(1360, 880);

	wallVec.push_back(wall);
	wallVec.back().setPozLWH(829, 520);

	wallVec.push_back(wall);
	wallVec.back().setPozMWH(600, 120);


}

void map_2(std::vector<Wall>& wallVec) {
	Wall wall;

	wallVec.push_back(wall);
	wallVec.back().setPozMWV(480, 580);

	wallVec.push_back(wall);
	wallVec.back().setPozMWH(353, 460);

	wallVec.push_back(wall);
	wallVec.back().setPozMWH(353, 700);

	wallVec.push_back(wall);
	wallVec.back().setPozLWV(960, 580);

	wallVec.push_back(wall);
	wallVec.back().setPozMWV(1440, 580);

	wallVec.push_back(wall);
	wallVec.back().setPozLWH(1400, 200);

	wallVec.push_back(wall);
	wallVec.back().setPozLWH(500, 200);

	wallVec.push_back(wall);
	wallVec.back().setPozMWV(350, 90);

	wallVec.push_back(wall);
	wallVec.back().setPozMWV(650, 90);

	wallVec.push_back(wall);
	wallVec.back().setPozMWH(0, 200);

	wallVec.push_back(wall);
	wallVec.back().setPozMWH(0, 600);

	wallVec.push_back(wall);
	wallVec.back().setPozLWH(1800, 10);

	wallVec.push_back(wall);
	wallVec.back().setPozLWV(1600, 810);

	wallVec.push_back(wall);
	wallVec.back().setPozMWV(1230, 10);
}

void mapSelector(std::vector<Wall>& wallVec) {
	std::random_device rd; //generator random brojeva za novu poziciju svaku igru
	std::mt19937 mt(rd());
	std::uniform_real_distribution<double> dist(0.0,3.0);

	if (dist(mt) > 1)
		map_1(wallVec);
	else
		map_2(wallVec);
}



void CollisionUpdate(Tank& p1,Target& t, std::vector<Wall> wallVec) {
	if (p1.poz.x < 0)
		p1.poz.x = 0;
	if (p1.poz.x > screen_width-50)
		p1.poz.x = screen_width-50;

	if (p1.poz.y < 0)
		p1.poz.y = 0;
	if (p1.poz.y > screen_height-30)
		p1.poz.y = screen_height-30;

	
	for (int j = 0; j < wallVec.size(); j++) {  ///zabrana prolaska tenka kroz zid
		if (wallVec.at(j).getVert()) {// provjera za orjentaciju zida
			if (p1.bodysize.x1 + 28 > wallVec.at(j).getX1() && p1.poz.x < wallVec.at(j).getX2() && p1.bodysize.y1 >= wallVec.at(j).getY1() - 50 && p1.bodysize.y2 <= wallVec.at(j).getY2() + 20)/// zabrana prolaska tenku za  zid sa desne strane
				p1.poz.x = wallVec.at(j).getX1() - 29;

			if (p1.bodysize.x2 - 10 > wallVec.at(j).getX2() && p1.poz.x < wallVec.at(j).getX1() && p1.bodysize.y1 >= wallVec.at(j).getY1() - 50 && p1.bodysize.y2 <= wallVec.at(j).getY2() + 20)// sa live
				p1.poz.x = wallVec.at(j).getX2();
		}
		else {			// horizontalne zidove
			if (p1.bodysize.y1 > wallVec.at(j).getY1() - 45 && p1.bodysize.y1 < wallVec.at(j).getY1() - 30 && p1.bodysize.x1 >= wallVec.at(j).getX1() - 20 && p1.bodysize.x2 <= wallVec.at(j).getX2())
				p1.poz.y = wallVec.at(j).getY1() - 38;

			if (p1.bodysize.y2 > wallVec.at(j).getY2() && p1.bodysize.y2 - 68 < wallVec.at(j).getY1() && p1.bodysize.x1 >= wallVec.at(j).getX1() - 20 && p1.bodysize.x2 <= wallVec.at(j).getX2())
				p1.poz.y = wallVec.at(j).getY2();
		}
	}

	for (int i = 0; i < p1.getActiveBulSize(); i++) {//  odbijanje metka

		if (p1.activeBul.at(i).getPozx() < 0)
			p1.activeBul.at(i).changeBounx();

		if (p1.activeBul.at(i).getPozx() > screen_width)
			p1.activeBul.at(i).changeBounx();

		if (p1.activeBul.at(i).getPozy() < 0)
			p1.activeBul.at(i).changeBouny();

		if (p1.activeBul.at(i).getPozy() > screen_height)
				p1.activeBul.at(i).changeBouny();
		
		/////////////////////////////////////////////////////////////////////

		for (int j = 0; j < wallVec.size(); j++) { // provjera za zidove
			if (wallVec.at(j).getVert()) {
				if (p1.activeBul.at(i).getPozx() >= wallVec.at(j).getX1() && p1.activeBul.at(i).getPozx() <= wallVec.at(j).getX2() && p1.activeBul.at(i).getPozy() >= wallVec.at(j).getY1() && p1.activeBul.at(i).getPozy() <= wallVec.at(j).getY2())
					p1.activeBul.at(i).changeBounx();
			}
			else
				if (p1.activeBul.at(i).getPozx() >= wallVec.at(j).getX1() && p1.activeBul.at(i).getPozx() <= wallVec.at(j).getX2() && p1.activeBul.at(i).getPozy() >= wallVec.at(j).getY1() && p1.activeBul.at(i).getPozy() <= wallVec.at(j).getY2())
					p1.activeBul.at(i).changeBouny();
		}
	}
	for (int i = 0; i < p1.getActiveBulSize(); i++) {
		if (p1.activeBul.at(i).getPozx() >= p1.getX1() && p1.activeBul.at(i).getPozx() <= p1.getX2() && p1.activeBul.at(i).getPozy() >= p1.getY1() && p1.activeBul.at(i).getPozy() <= p1.getY2() && (p1.activeBul.at(i).getLifespan() < 292)) {
			p1.eraseAB();
			p1.scoreDown();
			SDL_RenderCopy(renderer, texture_exp, NULL, p1.getPozAdress());
			SDL_RenderPresent(renderer);
			PlaySound(TEXT("assets\\exp.wav"), NULL, SND_FILENAME | SND_ASYNC);
			SDL_Delay(2000);
			p1.respawn();
			break;
		}
	

		if (p1.activeBul.at(i).getPozx() >= t.getX1() && p1.activeBul.at(i).getPozx() <= t.getX2() && p1.activeBul.at(i).getPozy() >= t.getY1() && p1.activeBul.at(i).getPozy() <= t.getY2()) {
			p1.eraseAB();
			p1.scoreUp();
			SDL_RenderCopy(renderer, texture_exp, NULL, t.getPozAdress());
			SDL_RenderPresent(renderer);
			PlaySound(TEXT("assets\\exp.wav"), NULL, SND_FILENAME | SND_ASYNC);
			SDL_Delay(2000);
			t.respawn();
			break;
		}
	}
}


void CollisionUpdate(Tank& p1, Tank& p2, std::vector<Wall> wallVec) {
	if (p1.poz.x < 0)
		p1.poz.x = 0;
	if (p1.poz.x > screen_width - 50)
		p1.poz.x = screen_width - 50;

	if (p1.poz.y < 0)
		p1.poz.y = 0;
	if (p1.poz.y > screen_height - 30)
		p1.poz.y = screen_height - 30;

	for (int j = 0; j < wallVec.size(); j++) {  ///zabrana prolaska tenka kroz zid
		if (wallVec.at(j).getVert()) {// provjera za orjentaciju zida
			if (p1.bodysize.x1 + 28 > wallVec.at(j).getX1() && p1.poz.x < wallVec.at(j).getX2() && p1.bodysize.y1 >= wallVec.at(j).getY1() - 50 && p1.bodysize.y2 <= wallVec.at(j).getY2()+20)/// zabrana prolaska tenku za  zid sa desne strane
				p1.poz.x = wallVec.at(j).getX1() - 29;

			if (p1.bodysize.x2 - 10 > wallVec.at(j).getX2() && p1.poz.x < wallVec.at(j).getX1() && p1.bodysize.y1 >= wallVec.at(j).getY1() - 50 && p1.bodysize.y2 <= wallVec.at(j).getY2()+20)// sa live
				p1.poz.x = wallVec.at(j).getX2();
		}
		else {			// horizontalne zidove
			if (p1.bodysize.y1 > wallVec.at(j).getY1() - 45 && p1.bodysize.y1 < wallVec.at(j).getY1() - 30 && p1.bodysize.x1 >= wallVec.at(j).getX1() - 20 && p1.bodysize.x2 <= wallVec.at(j).getX2())
				p1.poz.y = wallVec.at(j).getY1() - 38;

			if (p1.bodysize.y2 > wallVec.at(j).getY2() && p1.bodysize.y2 - 68 < wallVec.at(j).getY1() && p1.bodysize.x1 >= wallVec.at(j).getX1() - 20 && p1.bodysize.x2 <= wallVec.at(j).getX2())
				p1.poz.y = wallVec.at(j).getY2();
		}
	}

	if (p1.bullet.getSpeed() != 700.0) // provjera za howitzer (puca preko zidova)
		for (int i = 0; i < p1.getActiveBulSize(); i++) {//  odbijanje metka

			if (p1.activeBul.at(i).getPozx() < 0)
				p1.activeBul.at(i).changeBounx();

			if (p1.activeBul.at(i).getPozx() > screen_width)
				p1.activeBul.at(i).changeBounx();

			if (p1.activeBul.at(i).getPozy() < 0)
				p1.activeBul.at(i).changeBouny();

			if (p1.activeBul.at(i).getPozy() > screen_height)
				p1.activeBul.at(i).changeBouny();

			/////////////////////////////////////////////////////////////////////

			for (int j = 0; j < wallVec.size(); j++) { // provjera za zidove
				if (wallVec.at(j).getVert()) {
					if (p1.activeBul.at(i).getPozx() >= wallVec.at(j).getX1() && p1.activeBul.at(i).getPozx() <= wallVec.at(j).getX2() && p1.activeBul.at(i).getPozy() >= wallVec.at(j).getY1() && p1.activeBul.at(i).getPozy() <= wallVec.at(j).getY2())
						p1.activeBul.at(i).changeBounx();
				}
				else
					if (p1.activeBul.at(i).getPozx() >= wallVec.at(j).getX1() && p1.activeBul.at(i).getPozx() <= wallVec.at(j).getX2() && p1.activeBul.at(i).getPozy() >= wallVec.at(j).getY1() && p1.activeBul.at(i).getPozy() <= wallVec.at(j).getY2())
						p1.activeBul.at(i).changeBouny();
			}
		}
	for (int i = 0; i < p1.getActiveBulSize(); i++) {
		if (p1.activeBul.at(i).getPozx() >= p1.getX1() && p1.activeBul.at(i).getPozx() <= p1.getX2() && p1.activeBul.at(i).getPozy() >= p1.getY1() && p1.activeBul.at(i).getPozy() <= p1.getY2() && (p1.activeBul.at(i).getLifespan() < p1.bullet.ASDF())) {
			p1.eraseAB();
			p2.scoreUp();
			SDL_RenderCopy(renderer, texture_exp, NULL, p1.getPozAdress());
			SDL_RenderPresent(renderer);
			PlaySound(TEXT("assets\\exp.wav"), NULL, SND_FILENAME | SND_ASYNC);
			SDL_Delay(2000);
			p1.respawn();
			break;
		}

		if (p1.activeBul.at(i).getPozx() >= p2.getX1() && p1.activeBul.at(i).getPozx() <= p2.getX2() && p1.activeBul.at(i).getPozy() >= p2.getY1() && p1.activeBul.at(i).getPozy() <= p2.getY2()) {
			p1.eraseAB();
			p1.scoreUp();
			SDL_RenderCopy(renderer, texture_exp, NULL, p2.getPozAdress());
			SDL_RenderPresent(renderer);
			PlaySound(TEXT("assets\\exp.wav"), NULL, SND_FILENAME | SND_ASYNC);
			SDL_Delay(2000);
			p2.respawn();
			break;
		}
	}
}

Tank* tankSelection(std::string str ) {

	bool running = true;

	SDL_Rect button1, button2,button3;

	selectionMenuRender(button1, button2,button3,str);

	while (running) {



		SDL_Event e;
		int x = 0, y = 0;

		while (SDL_PollEvent(&e)) {
			if (e.type == SDL_QUIT) {
				running = false;
			}
			if (e.type == SDL_MOUSEBUTTONDOWN) {
				x = e.button.x;
				y = e.button.y;
				break;
			}
		}

		if (x >= button1.x && x <= button1.x + 200 && y >= button1.y - 25 && y <= button1.y + 50) {
			PlaySound(TEXT("assets\\click.wav"), NULL, SND_FILENAME | SND_ASYNC);

			return new multigun();
		}

		if (x >= button2.x && x <= button2.x + 200 && y >= button2.y - 25 && y <= button2.y + 50) {
			PlaySound(TEXT("assets\\click.wav"), NULL, SND_FILENAME | SND_ASYNC);

			return new Tank();
		}

		if (x >= button3.x && x <= button3.x + 200 && y >= button3.y - 25 && y <= button3.y + 50) {
			PlaySound(TEXT("assets\\click.wav"), NULL, SND_FILENAME | SND_ASYNC);

			return new Howitzer();
		}

	}
}
	
bool initSP(Tank& p1, Target& t) {

	if (!p1.loadTankTexture(renderer))
		return false;

	if (!t.loadTargetTexture(renderer)) 
		return false;

	SDL_Surface* temp = IMG_Load("assets\\explosion1.png");
	if (!temp) {
		std::cout << "faild to create temp for surface" << SDL_GetError() << std::endl;
		return false;
	}

	texture_exp = SDL_CreateTextureFromSurface(renderer, temp);
	if (!texture_exp) {
		std::cout << "faild to create texture_exp" << SDL_GetError() << std::endl;
		return false;
	}

	SDL_Surface* temp_w = IMG_Load("assets\\wall.png");
	if (!temp_w) {
		std::cout << "faild to create temp for surface" << SDL_GetError() << std::endl;
		return false;
	}

	texture_wall = SDL_CreateTextureFromSurface(renderer, temp_w);
	if (!texture_wall) {
		std::cout << "faild to create texture" << SDL_GetError() << std::endl;
		return false;
	}
	
	SDL_FreeSurface(temp_w);
	SDL_FreeSurface(temp);

	return true;
}

bool initMP(Tank& p1, Tank& p2) {
	if (!p1.loadTankTexture(renderer))
		return false;

	if (!p2.loadTankTexture(renderer))
		return false;

	SDL_Surface* temp = IMG_Load("assets\\explosion1.png");
	if (!temp) {
		std::cout << "faild to create temp for surface" << SDL_GetError() << std::endl;
		return false;
	}

	texture_exp = SDL_CreateTextureFromSurface(renderer, temp);
	if (!texture_exp) {
		std::cout << "faild to create texture_exp" << SDL_GetError() << std::endl;
		return false;
	}

	SDL_Surface* temp_w = IMG_Load("assets\\wall.png");
	if (!temp_w) {
		std::cout << "faild to create temp for surface" << SDL_GetError() << std::endl;
		return false;
	}

	texture_wall = SDL_CreateTextureFromSurface(renderer, temp_w);
	if (!texture_wall) {
		std::cout << "faild to create texture" << SDL_GetError() << std::endl;
		return false;
	}

	SDL_FreeSurface(temp_w);
	SDL_FreeSurface(temp);

	return true;
}

void loopSP(Tank& p1,Target& t, std::vector<Wall> wallVec) {
	bool running = true;

	Uint64 start= SDL_GetPerformanceCounter();
	Uint64 end;
	double delta_time;

	SDL_SetRenderDrawColor(renderer, 128, 128, 128, 255);
	SDL_RenderClear(renderer);

	SDL_Color foreground = { 0, 0, 0 };// boja za bodove

	while (running) {
		SDL_Event e;
		bool shoot = false;

		while (SDL_PollEvent(&e)) {
			if (e.type == SDL_QUIT) {
				running = false;
			}
			if (e.type == SDL_KEYDOWN) { //zaustavlja ispaljivanje vise metaka od jedanput
				shoot = true;
			}
		}
		const Uint8* state = SDL_GetKeyboardState(NULL);

		end = SDL_GetPerformanceCounter();
		delta_time = (double)(end - start) / (double)SDL_GetPerformanceFrequency();
		start = end;

		if (state[SDL_SCANCODE_TAB]) {// izlazak iz igre u glavni izbornik
			running = false;
			PlaySound(TEXT("assets\\click.wav"), NULL, SND_FILENAME | SND_ASYNC);
		}

		if (state[SDL_SCANCODE_W])
			p1.moveForw(delta_time);

		if (state[SDL_SCANCODE_S])
			p1.moveBack(delta_time);

		if (state[SDL_SCANCODE_A])
			p1.modRot(-130.0, delta_time);

		if (state[SDL_SCANCODE_D])
			p1.modRot(130.0, delta_time);

		if (shoot) {
			if (state[SDL_SCANCODE_SPACE]) {
				if (!p1.crowded()) {
					p1.b_pb();
					Bullet& b = p1.getLastBul();
					p1.fire(b);
				}
			}
		}
				
			
		SDL_RenderClear(renderer);// osvjezava poziciju texture

		for (int i = 0; i < p1.getActiveBulSize();i++) {// azurira kretnje metka u vectoru
			Bullet& b= p1.getBul(i);

			p1.bulTimeOut(i);
			if (p1.isBulAct(b)) { //render metka
				p1.bultime(i);
				p1.bulforw(delta_time,i);

				SDL_RenderCopy(renderer, p1.getBulText(), NULL, p1.getBulPozAdress(i));
			}
		}

		SDL_RenderCopyEx(renderer,p1.getTexture()  , NULL, p1.getPozAdress() , p1.getRot(), NULL, SDL_FLIP_NONE); //render tenka
		SDL_RenderCopy(renderer, t.getTexture(), NULL, t.getPozAdress());// render mete

		std::string s = p1.getScore();
		text_surf = TTF_RenderUTF8_Solid(font, s.c_str(), foreground);// texturea za render bodova
		score_board = SDL_CreateTextureFromSurface(renderer, text_surf);
		SDL_Rect dest; //render bodova;
		dest.x = 850;
		dest.y = 20;
		dest.w = 55;
		dest.h = 55;
		SDL_RenderCopy(renderer, score_board, NULL, &dest);

		for (int i = 0; i < wallVec.size(); i++) {// render zida;
			if (wallVec.at(i).getVert())
				SDL_RenderCopy(renderer,texture_wall, NULL, wallVec.at(i).getPozAdress());
			else
				SDL_RenderCopyEx(renderer, texture_wall, NULL, wallVec.at(i).getPozAdress(), 90.0, NULL, SDL_FLIP_NONE);
		}

		CollisionUpdate(p1,t,wallVec);


		SDL_RenderPresent(renderer);
		

		SDL_Delay(16); //60 fps cap
	}
}

void loopMP(Tank& p1, Tank& p2, std::vector<Wall> wallVec) {
	bool running = true;


	Uint64 start = SDL_GetPerformanceCounter();
	Uint64 end;
	double delta_time;

	SDL_SetRenderDrawColor(renderer, 128, 128, 128, 255);
	SDL_RenderClear(renderer);

	SDL_Color foreground = { 0, 0, 0 };// boja za bodove

	while (running) {
		SDL_Event e;
		bool shoot1 = false;
		bool shoot2 = false;

		while (SDL_PollEvent(&e)) {
			if (e.type == SDL_QUIT) {
				running = false;
			}
			if (e.type == SDL_KEYDOWN) { //zaustavlja ispaljivanje vise metaka od jedanput
				shoot1 = true;
				shoot2 = true;
			}
		}
		const Uint8* state = SDL_GetKeyboardState(NULL);

		end = SDL_GetPerformanceCounter();
		delta_time = (double)(end - start) / (double)SDL_GetPerformanceFrequency();
		start = end;

		if (state[SDL_SCANCODE_TAB]) {// izlazak iz igre u glavni izbornik
			running = false;
			PlaySound(TEXT("assets\\click.wav"), NULL, SND_FILENAME | SND_ASYNC);
		}

		if (state[SDL_SCANCODE_W])
			p1.moveForw(delta_time);

		if (state[SDL_SCANCODE_UP])
			p2.moveForw(delta_time);

		if (state[SDL_SCANCODE_S])
			p1.moveBack(delta_time);

		if (state[SDL_SCANCODE_DOWN])
			p2.moveBack(delta_time);

		if (state[SDL_SCANCODE_A])
			p1.modRot(-130.0, delta_time);

		if (state[SDL_SCANCODE_LEFT])
			p2.modRot(-130.0, delta_time);

		if (state[SDL_SCANCODE_D])
			p1.modRot(130.0, delta_time);

		if (state[SDL_SCANCODE_RIGHT])
			p2.modRot(130.0, delta_time);

		if (shoot1) {
			if (state[SDL_SCANCODE_SPACE]) {
				if (!p1.crowded()) {
					if (p1.getMaxLifespan() == 100) {//posebni uvjet za multigun zbog 3 metka sto ispaljuje
						p1.shooting3();
						
					}
					else
						p1.shooting();
				}
			}
		}

		if (shoot2) {
			if (state[SDL_SCANCODE_BACKSPACE] || state[SDL_SCANCODE_KP_0]) {
				if (!p2.crowded()) {
					if (p2.getMaxLifespan() == 100) {//posebni uvjet za multigun zbog 3 metka sto ispaljuje
						p2.shooting3();
					}
					else
						p2.shooting();
				}
			}
		}


		SDL_RenderClear(renderer);// osvjezava poziciju texture
		
			for (int i = 0; i < p1.getActiveBulSize(); i++) {// azurira kretnje metka u vectoru
				Bullet& b = p1.getBul(i);

				if (p1.getMaxLifespan() == 100) //posebni uvjet za multigun 
					p1.bulTimeOut3(i);
				else
					p1.bulTimeOut(i);

				if (p1.isBulAct(b)) { //render metka
					p1.bultime(i);
					p1.bulforw(delta_time, i);

					SDL_RenderCopy(renderer, p1.getBulText(), NULL, p1.getBulPozAdress(i));
				}
			}


		for (int i = 0; i < p2.getActiveBulSize(); i++) {// azurira kretnje metka u vectoru
			Bullet& b = p2.getBul(i);

			if (p2.getMaxLifespan() == 100) //posebni uvjet za multigun 
				p2.bulTimeOut3(i);
			else
				p2.bulTimeOut(i);

			if (p2.isBulAct(b)) { //render metka
				p2.bultime(i);
				p2.bulforw(delta_time, i);

				SDL_RenderCopy(renderer, p2.getBulText(), NULL, p2.getBulPozAdress(i));
			}
		}

		SDL_RenderCopyEx(renderer, p1.getTexture(), NULL, p1.getPozAdress(), p1.getRot(), NULL, SDL_FLIP_NONE); //render tenka1
		SDL_RenderCopyEx(renderer, p2.getTexture(), NULL, p2.getPozAdress(), p2.getRot(), NULL, SDL_FLIP_NONE); //render tenka2
		SDL_SetTextureColorMod(p2.getTexture(),255,40,0);

		std::string s = p1.getScore();
		SDL_Color foreground = { 0, 255, 0 };// boja za bodove
		text_surf = TTF_RenderUTF8_Solid(font, s.c_str(), foreground);// texturea za render bodova p1
		score_board = SDL_CreateTextureFromSurface(renderer, text_surf);
		SDL_Rect dest; //render bodova;
		dest.x = 800;
		dest.y = 20;
		dest.w = 55;
		dest.h = 55;
		SDL_RenderCopy(renderer, score_board, NULL, &dest);

		s = p2.getScore();
		foreground = { 255, 0, 0 };// boja za bodove
		text_surf = TTF_RenderUTF8_Solid(font, s.c_str(), foreground);// texturea za render bodova p2
		score_board = SDL_CreateTextureFromSurface(renderer, text_surf);
		SDL_Rect dest2; //render bodova;
		dest2.x = 900;
		dest2.y = 20;
		dest2.w = 55;
		dest2.h = 55;
		SDL_RenderCopy(renderer, score_board, NULL, &dest2);

		for (int i = 0; i < wallVec.size(); i++) {// render zida;
			if (wallVec.at(i).getVert())
				SDL_RenderCopy(renderer, texture_wall, NULL, wallVec.at(i).getPozAdress());
			else
				SDL_RenderCopyEx(renderer, texture_wall, NULL, wallVec.at(i).getPozAdress(), 90.0, NULL, SDL_FLIP_NONE);
		}

		CollisionUpdate(p1, p2, wallVec);
		CollisionUpdate(p2, p1, wallVec);


		SDL_RenderPresent(renderer);


		SDL_Delay(16); //60 fps cap
	}
}

void killSP(Tank& p1,Target& t){
	
	SDL_DestroyTexture(texture_exp);
	SDL_DestroyTexture(texture_wall);
	p1.killTexture();
	t.killTexture();
}

void killMP(Tank& p1, Tank& p2) {

	SDL_DestroyTexture(texture_exp);
	SDL_DestroyTexture(texture_wall);
	p1.killTexture();
	p2.killTexture();
}

int singlePlayer(){
	Tank p1;
	Target t;
	std::vector<Wall> wallVec;

	mapSelector(wallVec);

	if (!initSP(p1, t))
		return 1;

	loopSP(p1, t, wallVec);

	killSP(p1, t);

	return 0;
}

int multiPlayer(Tank* p1,Tank* p2){
	std::vector<Wall> wallVec;

	//map_2(wallVec);

	mapSelector(wallVec);

	if (!initMP(*p1, *p2)) {
		return 1;
	}

	loopMP(*p1, *p2,wallVec);

	killMP(*p1, *p2);

	return 0;
}

void mainMenuRender(SDL_Rect& button1, SDL_Rect& button2){

	PlaySound(TEXT("assets\\main-menu.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);

	SDL_SetRenderDrawColor(renderer, 240, 255, 255, 255);
	SDL_RenderClear(renderer);

	SDL_Color foreground = { 0, 0, 0 };// boja za text

	button1.x = 633;
	button1.y = 533;
	button1.w = 200;
	button1.h = 50;
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);//render za botun
	SDL_RenderDrawRect(renderer, &button1);

	button2.x = 1033;
	button2.y = 533;
	button2.w = 200;
	button2.h = 50;
	SDL_RenderDrawRect(renderer, &button2);

	text_surf = TTF_RenderUTF8_Solid(font, "TANK TROUBLE", foreground);//render texta "TANK TROUBLE"
	score_board = SDL_CreateTextureFromSurface(renderer, text_surf);
	SDL_Rect dest;
	dest.x = 750;
	dest.y = 100;
	dest.w = 300;
	dest.h = 100;
	SDL_RenderCopy(renderer, score_board, NULL, &dest);

	text_surf = TTF_RenderUTF8_Solid(font, "SinglePlayer", foreground);
	score_board = SDL_CreateTextureFromSurface(renderer, text_surf);
	SDL_Rect dest1;
	dest1.x = 638;
	dest1.y = 533;
	dest1.w = 185;
	dest1.h = 60;
	SDL_RenderCopy(renderer, score_board, NULL, &dest1);

	text_surf = TTF_RenderUTF8_Solid(font, "MultiPlayer", foreground);
	score_board = SDL_CreateTextureFromSurface(renderer, text_surf);
	SDL_Rect dest2;
	dest2.x = 1038;
	dest2.y = 533;
	dest2.w = 185;
	dest2.h = 60;
	SDL_RenderCopy(renderer, score_board, NULL, &dest2);

	text_surf = TTF_RenderUTF8_Solid(font, "CHOSE A GAME MODE", foreground);
	score_board = SDL_CreateTextureFromSurface(renderer, text_surf);
	SDL_Rect dest3;
	dest3.x = 750;
	dest3.y = 400;
	dest3.w = 350;
	dest3.h = 70;
	SDL_RenderCopy(renderer, score_board, NULL, &dest3);

	SDL_RenderPresent(renderer);
}

void selectionMenuRender(SDL_Rect& button1, SDL_Rect& button2, SDL_Rect& button3, std::string str) {

	PlaySound(TEXT("assets\\main-menu.wav"), NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);

	SDL_SetRenderDrawColor(renderer, 240, 255, 240, 255);
	SDL_RenderClear(renderer);

	SDL_Color foreground = { 0, 0, 0 };// boja za text

	button1.x = 433;
	button1.y = 533;
	button1.w = 200;
	button1.h = 50;
	SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);//render za botun
	SDL_RenderDrawRect(renderer, &button1);

	button2.x = 833;
	button2.y = 533;
	button2.w = 200;
	button2.h = 50;
	SDL_RenderDrawRect(renderer, &button2);

	button3.x = 1233;
	button3.y = 533;
	button3.w = 200;
	button3.h = 50;
	SDL_RenderDrawRect(renderer, &button3);

	text_surf = TTF_RenderUTF8_Solid(font, "tank selection", foreground);//render texta "TANK TROUBLE"
	score_board = SDL_CreateTextureFromSurface(renderer, text_surf);
	SDL_Rect dest;
	dest.x = 780;
	dest.y = 100;
	dest.w = 300;
	dest.h = 100;
	SDL_RenderCopy(renderer, score_board, NULL, &dest);

	text_surf = TTF_RenderUTF8_Solid(font, "default tank", foreground);
	score_board = SDL_CreateTextureFromSurface(renderer, text_surf);
	SDL_Rect dest1;
	dest1.x = 838;
	dest1.y = 533;
	dest1.w = 185;
	dest1.h = 60;
	SDL_RenderCopy(renderer, score_board, NULL, &dest1);

	text_surf = TTF_RenderUTF8_Solid(font, "howitzer", foreground);
	score_board = SDL_CreateTextureFromSurface(renderer, text_surf);
	SDL_Rect dest2;
	dest2.x = 1238;
	dest2.y = 533;
	dest2.w = 185;
	dest2.h = 60;
	SDL_RenderCopy(renderer, score_board, NULL, &dest2);

	text_surf = TTF_RenderUTF8_Solid(font, "multigun", foreground);
	score_board = SDL_CreateTextureFromSurface(renderer, text_surf);
	SDL_Rect dest4;
	dest4.x = 438;
	dest4.y = 533;
	dest4.w = 185;
	dest4.h = 60;
	SDL_RenderCopy(renderer, score_board, NULL, &dest4);

	text_surf = TTF_RenderUTF8_Solid(font, str.c_str(), foreground);
	score_board = SDL_CreateTextureFromSurface(renderer, text_surf);
	SDL_Rect dest3;
	dest3.x = 700;
	dest3.y = 400;
	dest3.w = 500;
	dest3.h = 70;
	SDL_RenderCopy(renderer, score_board, NULL, &dest3);

	text_surf = TTF_RenderUTF8_Solid(font, "info:3 times the gun, 3 times the fun", foreground);
	score_board = SDL_CreateTextureFromSurface(renderer, text_surf);
	SDL_Rect desc1;
	desc1.x = 438;
	desc1.y = 600;
	desc1.w = 305;
	desc1.h = 20;
	SDL_RenderCopy(renderer, score_board, NULL, &desc1);
	text_surf = TTF_RenderUTF8_Solid(font, "con:bigger size and shorter range", foreground);
	score_board = SDL_CreateTextureFromSurface(renderer, text_surf);
	SDL_Rect desc11;
	desc11.x = 438;
	desc11.y = 620;
	desc11.w = 305;
	desc11.h = 20;
	SDL_RenderCopy(renderer, score_board, NULL, &desc11);

	text_surf = TTF_RenderUTF8_Solid(font, "info: good all rounder", foreground);
	score_board = SDL_CreateTextureFromSurface(renderer, text_surf);
	SDL_Rect desc2;
	desc2.x = 838;
	desc2.y = 600;
	desc2.w = 205;
	desc2.h = 20;
	SDL_RenderCopy(renderer, score_board, NULL, &desc2);

	text_surf = TTF_RenderUTF8_Solid(font, "info: faster bullet that flyes above walls", foreground);
	score_board = SDL_CreateTextureFromSurface(renderer, text_surf);
	SDL_Rect desc3;
	desc3.x = 1238;
	desc3.y = 600;
	desc3.w = 305;
	desc3.h = 20;
	SDL_RenderCopy(renderer, score_board, NULL, &desc3);
	text_surf = TTF_RenderUTF8_Solid(font, "con:slower rotation speed", foreground);
	score_board = SDL_CreateTextureFromSurface(renderer, text_surf);
	SDL_Rect desc31;
	desc31.x = 1238;
	desc31.y = 620;
	desc31.w = 305;
	desc31.h = 20;
	SDL_RenderCopy(renderer, score_board, NULL, &desc31);


	SDL_RenderPresent(renderer);
}

bool mainMenu(int size) {

	if (SDL_Init(SDL_INIT_EVERYTHING < 0)) {
		std::cout << "faild to init" << SDL_GetError() << std::endl;
		return false;
	}
	window = SDL_CreateWindow("Tank trouble", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, screen_width, screen_height, size);
	if (!window) {
		std::cout << "faild to create window" << SDL_GetError() << std::endl;
		return false;
	}
	renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
	if (!renderer) {
		std::cout << "faild to create renderer" << SDL_GetError() << std::endl;
		return false;
	}
	if (TTF_Init() < 0) {
		std::cout << "Error intializing SDL_ttf: " << TTF_GetError() << std::endl;
		return false;
	}
	font = TTF_OpenFont("assets\\AmericanCaptain-MdEY.otf", 72);
	if (!font) {
		std::cout << "faild to create font\n" << SDL_GetError() << std::endl;
		return false;
	}

	bool running = true;

	SDL_Rect button1, button2;

	mainMenuRender(button1, button2);

	while (running) {

	
				
		SDL_Event e;
		int x=0, y=0;

		while (SDL_PollEvent(&e)) {
			if (e.type == SDL_QUIT) {
				running = false;
			}

			if (e.type == SDL_MOUSEBUTTONDOWN) {
				x = e.button.x;
				y = e.button.y;
				break;
			}

		}

		const Uint8* state = SDL_GetKeyboardState(NULL);

		if (state[SDL_SCANCODE_ESCAPE]) 
			running = false;

		if (state[SDL_SCANCODE_F5]) {
			size=4097;//native resolution
			SDL_SetWindowFullscreen(window,size);
		}

		if (state[SDL_SCANCODE_F6]) {
			size=1;//streched fullscreen
			SDL_SetWindowFullscreen(window, size);
		}
		

		if (x >= button1.x && x <= button1.x + 200 && y >= button1.y - 25 && y <= button1.y + 50) {
			PlaySound(TEXT("assets\\click.wav"), NULL, SND_FILENAME | SND_ASYNC );
			singlePlayer();
			mainMenuRender(button1, button2);//pri izlasku iz runde rendera main menu
		}

		if (x >= button2.x && x <= button2.x + 200 && y >= button2.y - 25 && y <= button2.y + 50) {
			PlaySound(TEXT("assets\\click.wav"), NULL, SND_FILENAME | SND_ASYNC);
			Tank* p1=tankSelection("player 1 select your tank");
			Tank* p2=tankSelection("player 2 select your tank");
			PlaySound(TEXT("assets\\click.wav"), NULL, SND_FILENAME | SND_ASYNC);
			multiPlayer(p1,p2);
			delete p1;
			delete p2;
			mainMenuRender(button1, button2); //pri izlasku iz runde rendera main menu
		}

	}
	
	SDL_DestroyTexture(score_board);
	SDL_FreeSurface(text_surf);
	TTF_CloseFont(font);
	SDL_DestroyRenderer(renderer);
	SDL_DestroyWindow(window);

	SDL_Quit();
	return true;
}