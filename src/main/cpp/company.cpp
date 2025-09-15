#include "Company.h"
#include "Config.h"
#include <iostream>
#include <cstdlib>

using namespace std;

Company::Company(string nm) //constructor for the company, gives starting money, workforce and population, takes in a string for the company's name
    : name(nm), money(Config::STARTING_MONEY), workforce(Config::STARTING_WORKFORCE), income(0), population(Config::STARTING_POPULATION), ships(1) {}

void Company::displayStatus() { //displays the current status of the company
    cout<<"Company: " << name
    << " | Money: " << money
    << " | Population: " << population
    << " | Workforce: " << workforce
    << " | Income: " << income << endl;
}

std::string Company::getName(){ //getter for the company name (returns a string)
    return name;
}

int Company::getShips(){
    return ships;
}

std::vector<Province*> Company::getOwnedProvinces(){ //getter for the company's owned provinces (returns a vector of Province pointers)
    return ownedProvinces;
}

std::vector<Province*> Company::getNeighbourProvinces(){
    return neighbourProvinces;
}

void Company::attemptColonise(int y, int x, std::vector<std::vector<std::unique_ptr<Province>>>& provinces){ //attempts to colonise a specific province using company money and workforce
    Province& p = *provinces[y][x];
    cout << "Attempting to colonise " << p.getName() << "...\n";
    if(this->canAffordColonisation(p)==false){
        return;
    }
    this->applyColonisation(p);
    this->expandColonisableFrontier(y, x, provinces);
}

bool Company::canAffordColonisation(Province &p){
    if (p.isColonised()) {
        cout << "Province is already owned by " << (p.getOwner()->getName()) <<"!\n";
        return false;
    }
    if (p.isColonisable()) {
        cout << "Despite our best efforts, this province isn't colonisable.\n";
        return false;
    }
    int investment = Config::BASE_INVESTMENT + p.getStrength();
    int manpowerCost = p.getStrength()/Config::MANPOWER_FACTOR;

    if (money<investment || workforce < manpowerCost){ //if we dont have the workforce or the money
        cout << "We simply do not have the money or workforce to colonise this province.\n";
        return false;
    }
    cout << "Successful colonisation!\n";
    money -= investment; //taking the invested money from our money
    workforce -=manpowerCost; //taking the manpower costfrom our workforce
    cout << manpowerCost << " of our workforce has been lost in the colonisation effort.\n";
    cout << investment << " of our gold has been invested in the colonisation effort.\n";
    return true;
}

void Company::applyColonisation(Province &p){
    bool firstProv = ownedProvinces.empty();
    if (firstProv) { //if this is our first province
        cout << population << " people on our boats have arrived at our new colony.\n";
        population=0;
        ships=-1;
    }
    p.coloniseProvince(this, firstProv); //set the province to be colonised by this company
    ownedProvinces.push_back(&p); //add province to our owned provinces
}

void Company::expandColonisableFrontier(int y, int x, std::vector<std::vector<std::unique_ptr<Province>>>& provinces){
    std::vector<std::pair<int,int>> directions = { //vector of pairs for each cardinal direction
        {0, -1}, // north
        {0,  1}, // south
        {-1, 0}, // west
        {1,  0}  // east
    };
    for(int d = 0; d<directions.size(); d++){ //for the directions
        std::pair<int,int> currDirection = directions.at(d); //the current direction being looked at
        int ny = currDirection.second + y;
        int nx = currDirection.first + x;
        if(ny>=0 && ny<provinces.size() && nx>=0 && nx<provinces[ny].size()){
            Province &neighbour = *provinces[ny][nx];
            if(!neighbour.isColonised()){
                if(neighbour.getTerrain()!=Terrain::Sea){
                    neighbour.setColonisable(true);
                    cout<< neighbour.getName() << " is colonisable!\n";
                    neighbourProvinces.push_back(&neighbour);
                } else {
                    cout<< "Even our best sailors cannot colonise the sea. \n";
                }
            } else {
                cout<< "It appears this province has already been colonised! Perhaps we should ready our armies... \n";
            }
        } else {
            cout<< "The edge of the map has been reached! Perhaps it is a flat earth... \n";
        }
    }
}


void Company::updateIncome(int newIncome){
}

void Company::endTurnUpdate(){ //ends the turn for the company, going through its provinces to update their income and population and then updating its workforce and money
    income =0;
    population =0;
    for(Province* province : ownedProvinces){
        province->updatePopulation();
        province->updateIncome();
        income += province->getIncome();
        population += province->getPopulation();
    }
    workforce += (population*0.2);
    money += income;
}