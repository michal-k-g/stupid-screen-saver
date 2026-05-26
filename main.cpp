#include <SFML/Graphics.hpp>
#include <bits/stdc++.h>

#include "Useful Functions.h"

using namespace sf;
using namespace std;


RenderWindow okno(VideoMode (1920, 1080), "wygaszacz mózgu", sf::Style::Fullscreen);
Event zdazenie;

Clock afk();


class prostokomt {
	public:
		RectangleShape duch;
		double speedX, speedY;
		
		prostokomt (double speetX, double speetY, int posX = rand() % (okno.getSize().x - 130), int posY = rand() % (okno.getSize().y - 130)) 
		: speedX (speetX), speedY(speetY) 
		{
	    	duch.setSize (Vector2f (120, 120));
	    	duch.setOutlineThickness (5);
	    	duch.setFillColor (Color (0, 0, 0, 0));
	    	duch.setOutlineColor (Color (rand() % 256, rand() % 256, rand() % 256));
	    	
	    	duch.setPosition (posX, posY);
		}
		
};



int main () {
	
	
	srand(clock());
	okno.setFramerateLimit(60);
	okno.setPosition (Vector2i (-10, 0));
	okno.setVerticalSyncEnabled (true);
    
    
    
    // robienie prostokomtów
    vector <prostokomt> pros;
    
    int a = rand () % 10 - 5;
	int b = rand () % 10 - 5;
	pros.emplace_back (b, a);
    
    
    
    //pêtla programu
    while (okno.isOpen()) {

        // zamykanie okna
        while (okno.pollEvent(zdazenie)) {
            if (zdazenie.type == zdazenie.Closed || KPR (Keyboard::Escape)) okno.close(); 
            
            // nowy Duch
            if (zdazenie.key.code == Keyboard::Space && Keyboard::isKeyPressed (Keyboard::Space)) {
            	
            	int a, b, c, d;
            	bool bad = true;
				a = rand () % 10 - 5;
		    	b = rand () % 10 - 5;
        		
				while (bad) {
					c = rand() % (okno.getSize().x - 130);
					d = rand() % (okno.getSize().y - 130);
        			int iCenter[2] = {c + 60, d + 60};
			    	
			    	bad = false;
			    	
			    	// sprawdzamy, czy nie spawni siê na innym prostok¹cie
			    	for (int j = 0; j < pros.size(); j++) {
						int jCenter[2] = {pros[j].duch.getPosition().x + 60, pros[j].duch.getPosition().y + 60};
						
						int xDis = abs(iCenter[0] - jCenter[0]);
						int yDis = abs(iCenter[1] - jCenter[1]);
						if (xDis <= 140 && yDis <= 140) bad = true;
					}
				}
			    
				pros.emplace_back (b, a, c, d);
			}
        }
        
        
        // r¹czkowanie duchów
        for (int i = 0; i < pros.size(); i++) {
        	pros[i].duch.move (pros[i].speedX, pros[i].speedY);
        }
        
        for (int i = 0; i < pros.size(); i++) {        	
        	
        	// kolizje ze œcian¹
        	if (pros[i].duch.getPosition().x <= pros[i].duch.getOutlineThickness()) pros[i].speedX = -(pros[i].speedX);
        	if (pros[i].duch.getPosition().y <= pros[i].duch.getOutlineThickness()) pros[i].speedY = -(pros[i].speedY);
        	
        	if (pros[i].duch.getPosition().x + pros[i].duch.getSize().x + pros[i].duch.getOutlineThickness() >= okno.getSize().x) pros[i].speedX = -(pros[i].speedX);
        	if (pros[i].duch.getPosition().y + pros[i].duch.getSize().y + pros[i].duch.getOutlineThickness() >= okno.getSize().y) pros[i].speedY = -(pros[i].speedY);
        	
        	int iCenter[2] = {pros[i].duch.getPosition().x + 60, pros[i].duch.getPosition().y + 60};
        	
        	
        	// kolizje ze sob¹
        	for (int j = i + 1; j < pros.size(); j++) {     		
				int jCenter[2] = {pros[j].duch.getPosition().x + 60, pros[j].duch.getPosition().y + 60};
				
				int xDis = abs(iCenter[0] - jCenter[0]);
				int yDis = abs(iCenter[1] - jCenter[1]);
				if (xDis > 130 || yDis > 130) continue;
				
				if (xDis > yDis) swap (pros[i].speedX, pros[j].speedX);
				else swap (pros[i].speedY, pros[j].speedY);
			}
		}
        
        
        okno.clear(Color (0, 0, 0, 0));
        
        // rysowanie wszystkiego
        for (int i = 0; i < pros.size(); i++) {
        	okno.draw (pros[i].duch);
		}

        okno.display();
    }
}
