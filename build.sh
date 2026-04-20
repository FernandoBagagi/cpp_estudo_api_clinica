#!/bin/bash
set -e  # para tudo se qualquer comando falhar

echo "🔨 Limpando build..."
rm -rf build

echo "📁 Criando build..."
mkdir build
cd build

echo "⚙️ Rodando CMake..."
cmake ..

echo "🏗️ Compilando..."
cmake --build .

echo "🚀 Executando..."
./app