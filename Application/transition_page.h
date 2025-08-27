#ifndef __TRANSITION_PAGE_H
#define __TRANSITION_PAGE_H

#include "page_stack.h"
#include "operation_types.h"

extern PageInfo transitionPage;

void SetTransitionMessage(const char* message);
void SetTransitionOperation(OperationType op, OperationData data);

#endif