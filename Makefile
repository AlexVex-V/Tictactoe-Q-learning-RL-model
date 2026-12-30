tictactoe: main.cpp RLmodel.cpp RLmodel.hpp
	g++ -Wall -O2 main.cpp RLmodel.cpp -o tictactoe -lraylib -lGL -lm -lpthread -ldl -lrt -lX11