#include <string>
#include <sstream>
#include <iomanip>
#include <cmath>

#include "utils/DoubleUtils.h"

std::string DoubleUtils::formatar(
    long double numero,
    int largura,
    int escala,
    Arredondamento tipo,
    bool zerosEsquerda)
{
    long double fator = std::pow(10.0L, escala);
    long double valor = numero * fator;

    long double arredondado = aplicarArredondamento(valor, tipo);

    long double resultado = arredondado / fator;

    std::ostringstream oss;

    if (zerosEsquerda)
    {
        oss << std::setw(largura)
            << std::setfill('0');
    }

    oss << std::fixed << std::setprecision(escala) << resultado;

    return oss.str();
}

long double DoubleUtils::aplicarArredondamento(
    long double valor,
    Arredondamento tipo)
{
    switch (tipo)
    {
    case Arredondamento::HALF_UP:
        return std::floor(valor + 0.5L);

    case Arredondamento::HALF_DOWN:
        return std::ceil(valor - 0.5L);

    case Arredondamento::HALF_EVEN:
    {
        auto inteiro = static_cast<long long>(std::floor(valor));
        long double frac = valor - inteiro;

        if (frac > 0.5L) {
            return std::ceil(valor);
        }

        if (frac < 0.5L) {
            return std::floor(valor);
        }

        // exatamente .5 → par
        if (isNumeroPar(inteiro)) {
            return static_cast<long double>(inteiro);
        } else {
            return inteiro + 1.0L;
        }
    }

    case Arredondamento::TRUNC:
        return std::trunc(valor);
    }

    return valor;
}

bool DoubleUtils::isNumeroPar(long long inteiro) {
    return inteiro % 2 == 0;
}
