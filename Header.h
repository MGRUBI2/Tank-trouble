#pragma once
#pragma comment(lib, "WinMM.lib")// popravia zvuk 
#include <iostream>
#include <SDL.h>
#include <SDL_image.h>
#include <SDL_ttf.h>
#include <cmath>
#include <time.h>
#include <vector>
#include <string>
#include <windows.h>
#include <mmsystem.h>
#include <random>

typedef struct Hitbox { //koliko mjesta zauzima tijelo (bitno za collision system )
	int x1, x2, y1, y2;
}BodySize;

class Wall {
	bool vertical;
	BodySize bodysize;
	SDL_Rect poz;
	SDL_Texture* texture;
public:
	bool getVert() { return vertical; }

	void setPozLWV(int x, int y) { //long wall vertical
		vertical = true;
		poz.x = x; 
		poz.y = y;
		poz.w = 100; 
		poz.h = 500; 

		bodysize.x1 = poz.x+30 ; //nesmi bit tanje od 20
		bodysize.x2 = poz.x+50 ;
		bodysize.y1 = poz.y ;
		bodysize.y2 = poz.y+500 ;
	}

	void setPozLWH(int x, int y) { //long wall horizontal
		vertical = false;
		poz.x = x;
		poz.y = y;
		poz.w = 100;
		poz.h = 500;

		bodysize.x1 = poz.x -200;
		bodysize.x2 = poz.x +300;
		bodysize.y1 = poz.y+230;
		bodysize.y2 = poz.y +250;
	}


	void setPozMWV(int x, int y) { //medium wall vertical
		vertical = true;
		poz.x = x;
		poz.y = y;
		poz.w = 100;
		poz.h = 250;

		bodysize.x1 = poz.x + 30; //nesmi bit tanje od 20
		bodysize.x2 = poz.x + 50;
		bodysize.y1 = poz.y;
		bodysize.y2 = poz.y + 250;
	}

	void setPozMWH(int x, int y) { //medium wall horizontal
		vertical = false;
		poz.x = x;
		poz.y = y;
		poz.w = 100;
		poz.h = 250;

		bodysize.x1 = poz.x -100; 
		bodysize.x2 = poz.x +150;
		bodysize.y1 = poz.y+105;
		bodysize.y2 = poz.y +125;
	}

	int getX1() { return bodysize.x1; }
	int getX2() { return bodysize.x2; }
	int getY1() { return bodysize.y1; }
	int getY2() { return bodysize.y2; }


	SDL_Texture* getTexture() { return texture; }
	SDL_Rect* getPozAdress() { return &poz; }
	
};


class Target {
	BodySize bodysize;
	SDL_Rect poz;
	SDL_Texture* texture;
public:
	Target() {
		std::random_device rd; //generator random brojeva za novu poziciju svaku igru
		std::mt19937 mt(rd());
		std::uniform_real_distribution<double> dist(1.0, 1000.0);

		poz.w = 50; poz.h = 50; poz.x = dist(mt); poz.y = dist(mt);
		bodysize.x1 = poz.x + 5;
		bodysize.x2 = poz.x + 35;
		bodysize.y1 = poz.y - 10;
		bodysize.y2 = poz.y + 30;
	};

	int getX1() { return bodysize.x1; }
	int getX2() { return bodysize.x2; }
	int getY1() { return bodysize.y1; }
	int getY2() { return bodysize.y2; }

	void respawn() {
		std::random_device rd; //generator random brojeva za novu poziciju 
		std::mt19937 mt(rd());
		std::uniform_real_distribution<double> dist(1.0, 1000.0);

		poz.x = dist(mt);
		poz.y = dist(mt);

		bodysize.x1 = poz.x + 5;
		bodysize.x2 = poz.x + 35;
		bodysize.y1 = poz.y - 10;
		bodysize.y2 = poz.y + 30;
	}

	SDL_Rect* getPozAdress() { return &poz; }
	SDL_Texture* getTexture() { return texture; }

	bool loadTargetTexture(SDL_Renderer* renderer) {

		SDL_Surface* temp = IMG_Load("assets\\target.png");
		if (!temp) {
			std::cout << "faild to create temp for surface" << SDL_GetError() << std::endl;
			return false;
		}

		texture = SDL_CreateTextureFromSurface(renderer, temp);
		if (!texture) {
			std::cout << "faild to create texture" << SDL_GetError() << std::endl;
			return false;
		}

		SDL_FreeSurface(temp);
		return true;
	}

	void killTexture() {
		SDL_DestroyTexture(texture);
	}

	friend class Tank;
	friend void CollisionUpdate(Tank& p1, Target& t, std::vector<Wall> wallVec);
};


class Bullet {
	double speed,rot;
	int lifespan,max_lifespan,bouncex,bouncey;
	bool active;
	SDL_Rect poz;
	SDL_Texture* texture;
public:
	Bullet() :speed(500), active(false),lifespan(300),max_lifespan(lifespan),bouncey(1), bouncex(1) {  poz.h = 20; poz.w = 20; }

	void setSpeed(double x) { speed = x; }
	double getSpeed() { return speed; }

	bool act(Bullet &b) { return b.active; }

	void time() { lifespan--; }
	bool timeOut() {  // deaktivira metak kada mu protekne vrijeme "lifespan"
		if (lifespan == 0) {
			active = false;
			lifespan = max_lifespan;
			return true;
		}
		return false;
	}

	void changeBouny() { bouncey *= -1; PlaySound(TEXT("assets\\bounce.wav"), NULL, SND_FILENAME|SND_ASYNC);} //mjenja smjer za odbijanje
	void changeBounx() { bouncex *= -1; PlaySound(TEXT("assets\\bounce.wav"), NULL, SND_FILENAME | SND_ASYNC);}

	int getLifespan() { return lifespan; }
	int ASDF() { return (max_lifespan*0.92); }//Anti-Self Destruction Function. tenkovi mogu ispaljivat metak bez da se uniste
	void setLifespan(int x) { lifespan=x; }
	void setMaxLifespan(int x) { max_lifespan=x; }
	int getMaxLifespan() {return max_lifespan; }

	SDL_Texture* getText() { return texture; }

	SDL_Rect getPoz() { return poz; }
	int getPozx() { return poz.x; }
	int getPozy() { return poz.y; }

	void modRot(double r,Bullet& b) { b.rot += r; }
	double getRot(Bullet b) {return b.rot; }
	

	void fire(int x, int y, int a, Bullet& b) { b.poz.x = x + 15; b.poz.y = y + 10; b.active = true; b.rot = a; }

	SDL_Rect* getPozAdress() { return &poz; }

	void bulForw(double delta_time){
		poz.y += speed* bouncey * std::sin(rot * (M_PI / 180))* delta_time;
		poz.x += speed* bouncex * std::cos(rot * (M_PI / 180))* delta_time;
	}

	bool loadBulletTexture(SDL_Renderer* renderer) {

		SDL_Surface* temp = IMG_Load("assets\\bullet.png");
		if (!temp) {
			std::cout << "failed to create temp for surface" << SDL_GetError() << std::endl;
			return false;
		}

		texture= SDL_CreateTextureFromSurface(renderer, temp);
		if (!texture) {
			std::cout << "failed to create texture" << SDL_GetError() << std::endl;
			return false;
		}

		SDL_FreeSurface(temp);
	}

	void killTexture() {
		SDL_DestroyTexture(texture);
	}

	friend class Tank;
};



class Tank {
protected:
	bool destroyed;
	double speed,rot;
	int score;
	Bullet bullet;
	std::vector<Bullet> activeBul; //cuva aktivne metke u vectoru
	BodySize bodysize;
	SDL_Rect poz;
	SDL_Texture* texture;
	
public:
	
	Tank() : destroyed(false), speed(300.0), rot(270.0) {
		std::random_device rd; //generator random brojeva za novu poziciju svaku igru
		std::mt19937 mt(rd());
		std::uniform_real_distribution<double> dist(1.0,1000.0);

		poz.w = 50; poz.h = 50; poz.x = dist(mt); poz.y = dist(mt);  
		bodySizeUpdate();
	};
	int getX1() { return bodysize.x1; }
	int getX2() { return bodysize.x2; }
	int getY1() { return bodysize.y1; }
	int getY2() { return bodysize.y2; }

	virtual void bodySizeUpdate() {
		bodysize.x1 = poz.x + 5;
		bodysize.x2 = poz.x + 35;
		bodysize.y1 = poz.y - 10;
		bodysize.y2 = poz.y + 50;
	}

	void respawn() {
		std::random_device rd; //generator random brojeva za novu poziciju 
		std::mt19937 mt(rd());
		std::uniform_real_distribution<double> dist(1.0, 1000.0);

		poz.x = dist(mt);
		poz.y = dist(mt);

		bodySizeUpdate();
	}

	void scoreUp () { score++; }
	void scoreDown () { score--; }
	std::string getScore() { return std::to_string(score);}

	virtual bool crowded() { return (activeBul.size() > 4) ? true: false; } // provjerava jeli tenk prekoracio max dozvoljenih metaka
	void b_pb() { activeBul.push_back(bullet); }//bullet.pushback
	void eraseAB() { activeBul.erase(activeBul.begin(),activeBul.end()); } //brise clanove activeBul
	int getActiveBulSize() { return activeBul.size(); }
	Bullet& getBul(int i) { return activeBul.at(i); }
	Bullet& getLastBul() { return activeBul.back(); }

	int getMaxLifespan() {return bullet.getMaxLifespan(); }

	void fire(Bullet &b) { bullet.fire(poz.x, poz.y, rot,b); }
	void fire1(Bullet &b) { bullet.fire(poz.x, poz.y, rot-10.0,b); } //posebna funkcija za multigun
	void fire2(Bullet &b) { bullet.fire(poz.x, poz.y, rot+10.0,b); }//posebna funkcija za multigun

	void bulforw(double delta_time, int i) { activeBul.at(i).bulForw(delta_time); }
	void bultime(int i) { activeBul.at(i).time(); }
	void bulTimeOut(int i) { if(activeBul.at(i).timeOut()) activeBul.erase(activeBul.begin()); }
	void bulTimeOut3(int i) { if(activeBul.at(i).timeOut()) activeBul.erase(activeBul.begin(), activeBul.begin()+3); }// za multigun

	void setSpeed(double x) { speed = x; }


	SDL_Texture* getTexture() { return texture; }

	SDL_Rect getPoz() { return poz; }
	SDL_Rect getBulPoz() { return bullet.getPoz(); }

	SDL_Rect* getPozAdress() { return &poz; }
	SDL_Rect* getBulPozAdress(int i) { return activeBul.at(i).getPozAdress(); }

	int SetPoz(int x,int y) { poz.x = x; poz.y = y; }

	int getRot() { return rot; }
	virtual void modRot(double a,double delta_time) { 
		rot += a*delta_time; 
		if (rot >= 360.0)
			rot -= 360;
		if (rot < 0)
			rot += 360;
	}

	void shooting() {
		b_pb();
		Bullet& b = getLastBul();
		fire(b);
	}

	void shooting3() {
		b_pb();
		Bullet& b = getLastBul();
		fire(b);

		b_pb();
		Bullet& b2 = getLastBul();
		fire1(b2);

		b_pb();
		Bullet& b3 = getLastBul();
		fire2(b3);
	}

	bool isBulAct(Bullet &b) { return bullet.act(b); }// provjerava jeli metak ispaljen
	SDL_Texture* getBulText() { return bullet.getText(); }

	void moveForw(double delta_time) {
				
		poz.y += speed * std::sin(rot * (M_PI / 180.0)) *delta_time;
		poz.x += speed * std::cos(rot * (M_PI / 180.0)) *delta_time;

		bodySizeUpdate();
		
	}

	void moveBack(double delta_time) {
		poz.y -= speed * std::sin(rot * (M_PI / 180.0)) * delta_time;
		poz.x -= speed * std::cos(rot * (M_PI / 180.0)) * delta_time;

		bodySizeUpdate();
	}

	virtual bool loadTankTexture(SDL_Renderer* renderer) {
		SDL_Surface* temp = IMG_Load("assets\\tank.png");
		if (!temp) {
			std::cout << "faild to create temp for surface" << SDL_GetError() << std::endl;
			return false;
		}

		texture = SDL_CreateTextureFromSurface(renderer, temp);
		if (!texture) {
			std::cout << "faild to create texture" << SDL_GetError() << std::endl;
			return false;
		}

		bullet.loadBulletTexture(renderer);

		SDL_FreeSurface(temp);
	}

	void killTexture() {
		bullet.killTexture();
		SDL_DestroyTexture(texture);
	}

	friend void CollisionUpdate(Tank& p1, Target& t, std::vector<Wall> wallVec);
	friend void CollisionUpdate(Tank& p1, Tank& p2, std::vector<Wall> wallVec);
	friend class Wall;

};

class Howitzer :public Tank {
public:
	Howitzer() {  bullet.setSpeed(700.0); }

	void modRot(double a, double delta_time) override{
		rot += a*0.7 * delta_time; // usporavanje rotacije
		if (rot >= 360.0)
			rot -= 360;
		if (rot < 0)
			rot += 360;
	}

	bool loadTankTexture(SDL_Renderer* renderer) override {
		SDL_Surface* temp = IMG_Load("assets\\howitzer.png");
		if (!temp) {
			std::cout << "faild to create temp for surface" << SDL_GetError() << std::endl;
			return false;
		}

		texture = SDL_CreateTextureFromSurface(renderer, temp);
		if (!texture) {
			std::cout << "faild to create texture" << SDL_GetError() << std::endl;
			return false;
		}

		bullet.loadBulletTexture(renderer);

		SDL_FreeSurface(temp);
	}
};

class multigun :public Tank {
public:
	multigun() {
		bullet.setLifespan(100);
		bullet.setSpeed(550); 
		bullet.setMaxLifespan(bullet.getLifespan());
		bodysize.x1 = poz.x -15;
		bodysize.x2 = poz.x + 37;
		bodysize.y1 = poz.y - 15;
		bodysize.y2 = poz.y + 45;
	}

	void bodySizeUpdate() {
		bodysize.x1 = poz.x -15;
		bodysize.x2 = poz.x + 37;
		bodysize.y1 = poz.y - 15;
		bodysize.y2 = poz.y + 45;
	}

	bool crowded() { return (activeBul.size() > 8) ? true : false; } // provjerava jeli tenk prekoracio max dozvoljenih metaka

	bool loadTankTexture(SDL_Renderer* renderer) override {
		SDL_Surface* temp = IMG_Load("assets\\3barrel.png");
		if (!temp) {
			std::cout << "faild to create temp for surface" << SDL_GetError() << std::endl;
			return false;
		}

		texture = SDL_CreateTextureFromSurface(renderer, temp);
		if (!texture) {
			std::cout << "faild to create texture" << SDL_GetError() << std::endl;
			return false;
		}

		bullet.loadBulletTexture(renderer);

		SDL_FreeSurface(temp);
	}


};

bool mainMenu(int size);

int singlePlayer();

bool initSP(Tank& p1, Target& t);
bool initMP(Tank& p1, Tank& p2);

void loopSP(Tank& p1, Target& t, std::vector<Wall> wallVec);

void killSP(Tank& p1, Target& t);
void killMP(Tank& p1, Tank& p2);

Tank* tankSelection(std::string str);

void mainMenuRender(SDL_Rect& button1, SDL_Rect& button2);
void selectionMenuRender(SDL_Rect& button1, SDL_Rect& button2, SDL_Rect& button3, std::string str);

void map_1(std::vector<Wall>& wallVec);
void map_2(std::vector<Wall>& wallVec);