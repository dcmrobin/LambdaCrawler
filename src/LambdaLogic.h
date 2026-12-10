#pragma once
#include "HelperFunctions.h"

extern std::string currentStatementString;
extern LambdaNode* rootNode;

LambdaNode* CreateNode(LambdaNodeType type, const std::string& name);
std::string ConvertNodeToString(LambdaNode* node);
void LambdaCleanup();
void TestStatement();