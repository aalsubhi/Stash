#include <stdint.h>
#include <inttypes.h>
int main(void)
{
uint8_t *FRAM_write_ptr;
for (uint8_t i=0; i<16; i++)
{
  FRAM_write_ptr[i] =i;
  printf("%d\n",FRAM_write_ptr[i]);

}


return 0;
}
