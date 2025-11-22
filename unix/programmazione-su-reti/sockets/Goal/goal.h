#ifndef __GOAL_H
#define __GOAL_H

#define GOAL_CRONIST_PORT 9000
#define GOAL_USER_PORT 9001

#define CR_WAIT 0
#define CR_START 1
#define CR_UPDATE 2
#define CR_END 3

#define ALREADY_PRESENT "A team already present"

#define GL_START -1
#define GL_UPDATE -2
#define GL_END -3

#define US_CONNECT 0   // 0 | Team Name
#define US_UPDATE 1    // 1 | Match ID
#define US_DISCONN 2   // 2 | Match ID
#define US_DISCONALL 3 // 3 | ........
#define US_GIVEMERES 4 // 4 | Team Name

#define WRONG_TEAM "$$WRONG TEAM$$"
#define RETRY_LATER "Waiting for incoming information"
#endif
