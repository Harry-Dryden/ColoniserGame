#include "Goods.h"

namespace Goods{
    std::vector<Good> goods = { //Vector of Goods
        Good("None",0,0,0), //ID =0 (Keep this way for province constructor)
        Good("Grain",1,40,10), //ID =1
        Good("Fish",1,30,8), //ID =2
        Good("Livestock",1,30,8), //ID =3
        Good("Spices",7,10,2),//ID =4
        Good("Iron",3,20,0), //ID =5
        Good("Gold",4,10,0),//ID =6
        Good("Gems",8,5,0),//ID =7
        Good("Wood",1,30,0), //ID =8
        Good("Furs",5,10,1), //ID =9
        Good("Stone",1,40,0), //ID =10
        Good("Fiber",1,15,1), //ID =11
        Good("Peat",2,10,0), //ID =12
        Good("Wool",2,30,2), //ID =13
        Good("Coal",2,30,0), //ID =14           
    };
}