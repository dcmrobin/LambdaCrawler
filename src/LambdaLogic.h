#pragma once
#include "HelperFunctions.h"

extern std::string currentStatementString;
extern LambdaNode* rootNode;
extern LambdaNode* answerNode;
extern std::vector<LambdaNode**> redexes;
extern std::vector<LambdaSlotInfo> slots;
extern int maxDepth;

LambdaNode* CreateNode(LambdaNodeType type, const std::string& name);
LambdaNode* CloneNode(LambdaNode* node);
void FindRedexes();
void BetaReduce(LambdaNode** slot);
std::string ConvertNodeToString(LambdaNode* node);
void LambdaCleanup();
void GenerateRoot();