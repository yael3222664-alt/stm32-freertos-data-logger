#ifndef INC_MUTEX_H_
#define INC_MUTEX_H_

#include "cmsis_os2.h"

/* בשלב הזה אפשר לא להשתמש – אבל הקובץ קיים ומוכן */
void mutex_init(void);

void lock_dist(void);
void unlock_dist(void);

void lock_temp(void);
void unlock_temp(void);

#endif /* INC_MUTEX_H_ */
