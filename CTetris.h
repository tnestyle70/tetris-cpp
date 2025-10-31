#pragma once
#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>
using namespace std;

class Tetris {
	int iR;
	int iC;
	bool running; 
	clock_t lastDrop;
	clock_t dropInterval; 
	vector<vector<int>> vPannel;
	vector<pair<int, int>> lBlock;
	vector<pair<int, int>> zBlock;
	vector<pair<int, int>> StuckBlock; //바닥에 닿은 블럭의 값을 담는 vector 선언
	vector<pair<int, int>> SelectedBlock; //선택된 블럭과 그렇지 않은 블럭을 분리한다. 블럭이 pannel의 최하단부에 닿았을 경우 selectedblock의 값을 변경해준다. 
public:
	void InitGame();
	void ShowPannel();
	void PlayGame();
	bool CanMoveDown(vector<pair<int, int>> vBlock);
	void MoveDown(vector<pair<int, int>> vBlock);
	bool CanMoveLeft();
	void MoveLeft();
	bool CanMoveRight();
	void MoveRight(); 
	void ClearBlock(); 
	void Pivot90();
	void PivotR90(); 
	bool LoseCheck(); 
	vector<pair<int, int>> RandomBlock();
};