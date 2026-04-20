#pragma once
#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>

#include "models/Arredondamento.h"

class DoubleUtils
{
public:
    static std::string formatar(
        long double numero,
        int largura,
        int escala,
        Arredondamento tipo,
        bool zerosEsquerda);

    static bool isNumeroPar(
        long double inteiro);

private:
    static long double aplicarArredondamento(
        long double valor,
        Arredondamento tipo);
};