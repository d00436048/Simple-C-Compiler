#pragma once

#define ShowMessages 1


// Define MSG(X) macro
#if ShowMessages == 0
#include <iostream>
#define MSG(X) (std::cout << X << std::endl)
#else
#define MSG(X) // No-op when ShowMessages is 0


#endif // DEBUG_H