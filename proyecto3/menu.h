#pragma once
#ifndef _MENU_H_
#define _MENU_H_

#include <string>
using namespace std;

class Menu {
public:
    static void principal();
    static void operaciones(const string& titulo);
    static void reportes();
};

#endif