#include <iostream>
#include <string>

class Souris{
private:
    static const int dMax = 1;
    float x;
    float x_prev;
    float y;
    float y_prev;
    std::string nom;
public:
    Souris();
    Souris(float abs, float ord, std::string id);
    void purchase(Souris other);
    float computeDistance(Souris other);
    bool isSamePosition(Souris other);
    friend std::ostream& operator<<(std::ostream& os, const Souris& souris);
    int getX();
    int getY();
};
