#pragma once
#include "HelperFunctions.h"

extern std::string currentStatementString;
extern LambdaNode* rootNode;
extern std::vector<LambdaNode*> redexes;

LambdaNode* CreateNode(LambdaNodeType type, const std::string& name);
LambdaNode* CloneNode(LambdaNode* node);
void FindRedexes(LambdaNode* root);
std::string ConvertNodeToString(LambdaNode* node);
void LambdaCleanup();
void TestStatement();