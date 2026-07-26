#ifndef GPTIM_H
#define GPTIM_H
#define SR_UIF (1U << 0)

void tim2_init(int freq);
void tim2_oc(int freq);
#endif // GPTIM_H
