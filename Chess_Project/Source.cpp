#include "stdafx.h"
#include "Pipe.h"
#include "Game.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <cstring>

using std::cout;
using std::endl;
using std::string;

static const char* codeDescription(char code)
{
	switch (code)
	{
	case '0': return "OK (valid move)";
	case '1': return "OK (check)";
	case '2': return "ERR: no piece at source";
	case '3': return "ERR: piece belongs to opponent / wrong turn";
	case '4': return "ERR: destination occupied by own piece";
	case '5': return "ERR: illegal piece move";
	case '6': return "ERR: invalid format / same square";
	case '7': return "ERR: move leaves king in check";
	case '8': return "OK (checkmate / game over)";
	default:  return "ERR: unknown code";
	}
}

int main()
{
	Pipe p;
	bool isConnect = p.connect();
	string ans;
	while (!isConnect)
	{
		cout << "cant connect to graphics" << endl;
		cout << "Do you try to connect again or exit? (0-try again, 1-exit)" << endl;
		std::cin >> ans;

		if (ans == "0")
		{
			cout << "trying connect again.." << endl;
			std::this_thread::sleep_for(std::chrono::milliseconds(5000));
			isConnect = p.connect();
		}
		else
		{
			p.close();
			return 0;
		}
	}

	Game game;
	string initStr = game.getInitString();
	char msgToGraphics[1024];
	strcpy_s(msgToGraphics, sizeof(msgToGraphics), initStr.c_str());
	p.sendMessageToGraphics(msgToGraphics);
	string msgFromGraphics = p.getMessageFromGraphics();
	while (msgFromGraphics != "quit")
	{
		char code = game.processMove(msgFromGraphics);
		msgToGraphics[0] = code;
		msgToGraphics[1] = '\0';
		cout << "[Move " << msgFromGraphics << "] -> code '" << code
			<< "' (" << codeDescription(code) << ")" << endl;
		p.sendMessageToGraphics(msgToGraphics);
		if (game.isGameOver())
		{
			break;
		}
		msgFromGraphics = p.getMessageFromGraphics();
	}
	p.close();
	return 0;
}
