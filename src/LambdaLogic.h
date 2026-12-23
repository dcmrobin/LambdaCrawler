#pragma once
#include "HelperFunctions.h"

extern std::string currentStatementString;
extern LambdaNode* rootNode;
extern LambdaNode* answerNode;
extern std::vector<LambdaNode**> redexes;
extern std::vector<LambdaSlotInfo> slots;
extern int maxDepth;
extern int safeNameNum;

LambdaNode* CreateNode(LambdaNodeType type, const std::string& name);
LambdaNode* CloneNode(LambdaNode* node);
LambdaNode* GenerateNormalNeutral(std::vector<std::string> scope, int depth);
void WrapIdentity();
void FindSlots();
int MinSteps(LambdaNode* node);
void FindRedexes();
void BetaReduce(LambdaNode** slot);
std::string ConvertNodeToString(LambdaNode* node);
void LambdaCleanup();
void GenerateRoot();