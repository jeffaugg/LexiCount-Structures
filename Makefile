#   make          -> compila e gera o executavel ./freq
#   make clean    -> remove o executavel
#   make exemplo  -> roda um teste rapido usando o README.txt como entrada

CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2
ALVO     = freq
CABECALHOS = Dicionario.hpp ArvoreAVL.hpp ArvoreRubroNegra.hpp \
             HashEncadeamento.hpp HashEnderecamentoAberto.hpp

$(ALVO): main.cpp $(CABECALHOS)
	$(CXX) $(CXXFLAGS) main.cpp -o $(ALVO)

exemplo: $(ALVO)
	./$(ALVO) avl README.txt frequencias.csv

clean:
	rm -f $(ALVO)

.PHONY: exemplo clean
