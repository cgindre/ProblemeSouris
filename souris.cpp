#include <math.h>

#include "souris.h"


Souris::Souris(){
    x_prev = 0;
    x = 0;
    y_prev = 0;
    y = 0;
    nom = "Personne";
}

Souris::Souris(float abs, float ord, std::string id){
    x_prev = abs;
    x = abs;
    y_prev = ord;
    y = ord;
    nom = id;
}

void Souris::purchase(Souris other){
    float vAbs = computeDistance(other);
    std::cout << "vAbs = " << vAbs << std::endl;
    std::cout << "x_prev = " << x_prev << " y_prev" << y_prev << std::endl;
    std::cout << "other.x_prev = " << other.x_prev << " other.y_prev" << other.y_prev << std::endl;
    std::cout << "vAbs = " << vAbs << std::endl;
    
    if(vAbs != 0.){
        x = x_prev + dMax * (other.x_prev - x_prev) / vAbs;
        y = y_prev + dMax * (other.y_prev - y_prev) / vAbs;
        
        x_prev = x;
        y_prev = y;
    }
    // Repere cartesien classique

/*
    // Deplacement suivant abscisse
    if((other.x_prev - x) > 0){
        x += dMax;
    }
    else if((other.x_prev - x) < 0){
        x -= dMax;
    }

    // Deplacement suivant ordonnee
    if((other.y_prev - y) > 0){
        y += dMax;
    }
    else if((other.y_prev - y) < 0){
        y -= dMax;
    }
*/
}

bool Souris::isSamePosition(Souris other){
    if(x == other.x && y == other.y){
        return true;
    }
    else return false;
}

float Souris::computeDistance(Souris other){
    std::cout << "x = " << x << " other.x = " << other.x << std::endl;
    float distanceCarre = (other.x - x)*(other.x - x) + (other.y - y)*(other.y - y);
    //std::cout << "distanceCarre = " << distanceCarre << std::endl;
    float distance = sqrt(distanceCarre);
    return distance;
}

std::ostream& operator<<(std::ostream& os, const Souris& souris){
    os << "x = " << souris.x << "\ny = " << souris.y << "\nnom = " << souris.nom << std::endl;
    return os;
}

int Souris::getX(){return (int)x;}
int Souris::getY(){return (int)y;}
