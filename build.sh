#!/bin/bash
set -e  # para tudo se qualquer comando falhar

echo "📁 Criando build..."
cd build

echo "⚙️ Rodando CMake..."
cmake ..

echo "🏗️ Compilando..."
cmake --build .

echo "🚀 Executando..."
./app