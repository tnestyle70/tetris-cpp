#include <iostream>
#include <vector>
#include <ctime>
#include <conio.h>
#include <cstdlib>
#include "CTetris.h"
#include <algorithm>
using namespace std; 


void Tetris::InitGame() {

	iR = 20; 
	iC = 10; 
	running = true; 
	lastDrop = clock();
	dropInterval = CLOCKS_PER_SEC;
	vPannel = vector<vector<int>>(iR, vector<int>(iC, 0)); 
	lBlock = { {0,3},{0,4},{0,5},{0,6} }; 
	zBlock = { {0,3}, {0,4}, {1,4}, {1,5} }; 
	SelectedBlock = RandomBlock(); //RandomBlock의 반환값을 랜덤하게 선택된 vector<pair<int,int>>로 받는다

}

vector<pair<int,int>> Tetris::RandomBlock() { //게임 시작 이후와 블럭이 더 이상 움직일 수 없는 상태가 되었을 때 SelectedBlock의 값을 업데이트하는 함수 
	int iRand = rand() % 2;

	if (iRand == 0) {
		SelectedBlock = lBlock; 
	}
	else if (iRand == 1) {
		SelectedBlock = zBlock;
	}

	return SelectedBlock; 
}

void Tetris::ShowPannel() {
	
	vPannel = vector<vector<int>>(iR, vector<int>(iC, 0)); 

	for (auto& p : SelectedBlock) {
		vPannel[p.first][p.second] = 8;
	}

	for (auto& p : StuckBlock) {
		vPannel[p.first][p.second] = 1;
	}

	for (int r = 0; r < iR; ++r) {
		for (int c = 0; c < iC; ++c) {
			if (vPannel[r][c] == 0) {
				cout << " .";
			}
			else if (vPannel[r][c] == 1) {
				cout << " #";
			}
			else if (vPannel[r][c] == 8) {
				cout << " @";
			}
			else cout << " ?";
		}
		cout << "\n";
	}
	/*
	for (auto row : vPannel) {
		for (auto col : row) {
			cout << col << ' ' << ' ';
		}
		cout << '\n';
	}
	*/
}

void Tetris::PlayGame() { //lBlock의 좌표가 존재하고 vPannel이 존재, 어떤 식으로 패널에 lBlock을 8로 띄울 수 있을까? 블럭에 대한 판단과 충돌 감지를 위한 판단을 나눠야 할까? 

	while (running) {
		auto now = clock(); 

		if (_kbhit()) {
			char c = _getch();

			switch (c) {
			case 'a': {
				MoveLeft();
				break;
			}
			case 's': { //s는 row - 1을 해주면 된다. 우선 방어는 r < 19일 때로 설정하고 나중에 충돌 구현해서 기능을 추가 
				MoveDown(SelectedBlock);
				ClearBlock();
				break;
			}
			case 'd': {
				MoveRight();
				break;
			}
			case 'q': {
				PivotR90();
				break;
			}
			case 'e': {
				Pivot90();
				break;
			}
			default: break;
			}
		}

		if (now - lastDrop >= dropInterval) {
			MoveDown(SelectedBlock);
			ClearBlock();
			lastDrop = now;
		}
		//렌더
		system("cls");
		ShowPannel(); 
	}
}

void Tetris::Pivot90() {
	if (SelectedBlock.empty()) {
		return; 
	}
	int PivotIndex = 1; 
	int iPivotRowIndex = SelectedBlock[PivotIndex].first;
	int iPivotColIndex = SelectedBlock[PivotIndex].second;

	vector<pair<int, int>> vPivotIndex;

	for (auto& p : SelectedBlock) { //원점을 기준으로 인덱스 값을 추출해서 빼준다. 
		//피벗 기준 상대 좌표
		int iRel_r = p.first - iPivotRowIndex;
		int iRel_c = p.second - iPivotColIndex;

		//-90도로 돌린 상대 좌표
		int iPivotR = iRel_c;
		int iPivotC = -iRel_r;

		//-90도 돌린 원본 좌표로 다시 반영
		int iRow = iPivotRowIndex + iPivotR;
		int iCol = iPivotColIndex + iPivotC;

		vPivotIndex.push_back({ iRow, iCol }); //변경된 index를 저장
	}
	//인덱스 충돌, 고정된 블럭이 있는지 검사 
	bool bCanApply = true;
	for (auto& p : vPivotIndex) {
		//Pivot한 인덱스들 중에서 값이 넘는 부분이 있다면 reuturn, 없으면 SelectedBlock에 vPivotIndex 값 대입
		if (p.first < 0 || p.first > iR - 1 || p.second < 0 || p.second > iC - 1) {
			bCanApply = false;
			break;
		}
		if (vPannel[p.first][p.second] == 1) {
			bCanApply = false;
			break;
		}
	}

	if (bCanApply) {
		SelectedBlock = vPivotIndex;
		return;
	}
}

void Tetris::PivotR90() {
	//블럭의 인덱스값들을 원점을 기준으로 계산해서 돌리고 그것을 인덱스에 반영한다.
	//r,c -> -c,r 이런 식으로 lBlock 기준 인덱스값이 변경된다. 
	if (SelectedBlock.empty()) {
		return; 
	}

	int PivotIndex = 1; 
	int iPivotRowIndex = SelectedBlock[PivotIndex].first;
	int iPivotColIndex = SelectedBlock[PivotIndex].second;

	vector<pair<int, int>> vPivotIndex; 

	for (auto& p : SelectedBlock) { //원점을 기준으로 인덱스 값을 추출해서 빼준다. 
		//피벗 기준 상대 좌표
		int iRel_r = p.first - iPivotRowIndex;
		int iRel_c = p.second - iPivotColIndex;

		//-90도로 돌린 상대 좌표
		int iPivotR = -iRel_c; 
		int iPivotC = iRel_r; 

		//-90도 돌린 원본 좌표로 다시 반영
		int iRow = iPivotRowIndex + iPivotR;
		int iCol = iPivotColIndex + iPivotC;

		vPivotIndex.push_back({iRow, iCol}); //변경된 index를 저장
	}
	//인덱스 충돌, 고정된 블럭이 있는지 검사 
	bool bCanApply = true; 
	for (auto& p : vPivotIndex) {
		//Pivot한 인덱스들 중에서 값이 넘는 부분이 있다면 reuturn, 없으면 SelectedBlock에 vPivotIndex 값 대입
		if (p.first < 0 || p.first > iR - 1 || p.second < 0 || p.second > iC - 1) {
			bCanApply = false; 
			break; 
		}
		if (vPannel[p.first][p.second] == 1) {
			bCanApply = false; 
			break; 
		}
	}

	if (bCanApply) {
		SelectedBlock = vPivotIndex;
		return; 
	}
}

bool Tetris::CanMoveRight() {
	for (auto& p : SelectedBlock) {
		int ir = p.first; int ic = p.second; 

		if (ic >= iC - 1) {
			return false; 
		}
		if (vPannel[ir][ic + 1] == 1) {
			return false; 
		}
	}
	return true; 
}

void Tetris::MoveRight() {
	if (CanMoveRight()) {
		for (auto& p : SelectedBlock) {
			p.second += 1;
		}
	}
	else return; 
}

bool Tetris::CanMoveLeft() { //블럭의 col index를 비교

	for (auto& p : SelectedBlock) {
		int ir = p.first; int ic = p.second;

		//인덱스 체크
		if (ic <= 0) {
			return false; 
		}
		//1블럭 체크
		if (vPannel[ir][ic - 1] == 1) {
			return false; 
		}
	}
	return true; 
}

void Tetris::MoveLeft() {
	if (CanMoveLeft()) {
		//내려갈 수 있는 경우 col - 1
		for (auto& p : SelectedBlock) {
			p.second -= 1;
		}
	}
	else return; //내려 갈 수 없는 경우 함수 종료 
}

bool Tetris::CanMoveDown(vector<pair<int,int>> vBlock) {

	for (auto& p : vBlock) {

		int ir = p.first; int ic = p.second;

		//인덱스가 범위를 벗어나는지 판단
		if (ir >= iR - 1) {
			return false;
		}

		//밑에 이미 고정된 1 블럭이 있는지 판단
		if (vPannel[ir + 1][ic] == 1) {
			return false;
		}
	}
	return true;
}

void Tetris::MoveDown(vector<pair<int, int>> vBlock) {

	//내려 갈 수 있는 경우 row index + 1
	if (CanMoveDown(vBlock)) {
		for (auto& p : SelectedBlock) {
			p.first += 1; 
		}
	}
	//내려 갈 수 없는 경우 StuckBlock에 SelectedBlock 대입, SelectedBlock에 RandomBlock 대입
	else {
		for (auto& p : SelectedBlock) {
			StuckBlock.push_back({ p.first, p.second }); //StuckBlock에 stuck된 블럭들의 좌표를 저장한다. 
		}

		SelectedBlock = RandomBlock(); 
	}

	LoseCheck(); 

	return;
}

bool Tetris::LoseCheck()
{
	//stuckblock의 index들 중에서 row == 0이면 게임 패배
	for (auto& p : StuckBlock) {
		if (p.first == 0) {
			cout << "게임 종료!" << endl;
			exit(0);
		}
		else continue; 
	}
	return false;
}

void Tetris::ClearBlock() {

	vector<pair<int, int>> vNewStuck; //새로운 stuckblock 벡터 할당

	vector<int> vFullLine;

	int row[20] = {0};

	for (auto& p : StuckBlock) { //해당 vector에는 값이 1인 좌표값들이 존재한다. 컨테이너는 블럭을 기준으로 가지고 있고 stuckblock은 좌표 하나만 가지고 있다. 
		row[p.first]++; //row의 숫자 증가 
	}

	for (int i = 0; i < 20; ++i) {
		if (row[i] == iC) {
			vFullLine.push_back(i); 
		}
	}

	if (vFullLine.empty()) return; //꽉 찬 줄이 존재하지 않을 경우 return

	//꽉 찬 줄이 존재할 경우 꽉 찬 줄들을 제거 -> 이후에 블럭들이 몇 줄 지워졌는지 판단해서 row 인덱스 감소

	for (auto row : vFullLine) { //꽉 찬 row 줄 반환, 꽉 찬 줄의 블럭들을 stuck 블럭에서 추출해서 제거 
		for (auto& p : StuckBlock) {
			if (p.first != row /* && p.first < row*/) {
				vNewStuck.push_back({ p.first, p.second }); 
			}
			else continue; 
		}
	}

	//nNewStuck에 가득 찬 줄이 존재하지 않는 블럭들에 대한 정보가 존재하고 vFullLine의 개수를 판단해서 위에 있는 블럭들을 한 칸 내린다.
	int iCountRow = vFullLine.size();
	int iDeletedRow = 0;

	for (auto& row : vFullLine) { //지워진 줄의 수만큼 for문 반복
		for (auto& p : vNewStuck) {
			if (p.first <= row) { //지워진 블럭을 제외한 블럭들 중에서 row의 값이 vFullLine의 값보다 작은 블럭들 row++
				p.first++;
			}
			else continue; 
		}
	}
	//블럭들을 다 제거하고 내린 블럭들에 대한 정보를 StuckBlock에 대입
	StuckBlock = vNewStuck; 
	
	return; 
}

int main() {
	srand(static_cast<unsigned int>(time(0))); 
	Tetris t; 
	t.InitGame(); 
	t.PlayGame(); 
}