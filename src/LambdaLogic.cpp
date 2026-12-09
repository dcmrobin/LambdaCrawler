#include "LambdaLogic.h"

std::string currentStatementString = "";
LambdaNode* rootNode = {nullptr};

void GenerateLambdaStatement() {
}

void Cleanup() {
    delete rootNode;
    rootNode = nullptr;
}