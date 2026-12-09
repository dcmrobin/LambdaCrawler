#pragma once
#include "HelperFunctions.h"

extern std::string currentStatementString;
extern LambdaNode* rootNode;

void GenerateLambdaStatement();
void Cleanup();