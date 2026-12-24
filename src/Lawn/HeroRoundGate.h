#pragma once
// A menu can reopen several times during one round. Only a new board/stage
// permits another round-entry animation; planting has its own instance state.
class HeroRoundGate {
    const void* board=nullptr;
    int stage=-1;
public:
    bool Enter(const void* nextBoard,int nextStage) {
        if(board==nextBoard&&stage==nextStage)return false;
        board=nextBoard;stage=nextStage;return true;
    }
    void Reset(){board=nullptr;stage=-1;}
};
