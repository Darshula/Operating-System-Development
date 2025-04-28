#include "fs.h"

/*  Modify  the state  of the open  file table to  close  *
 *  the 'fd' index and write the inode back to the block  *
    device.  If the  entry is already closed,  return an  *
 *  error.                                                */
int32 close(int32 fd) {
  if (oft[fd].state == FSTATE_CLOSED) {
    return -1;
  }
  uint32 inode_block_to_close = oft[fd].inode.id;
  write_bs(inode_block_to_close, 0, &oft[fd].inode, sizeof(inode_t));
  oft[fd].state = FSTATE_CLOSED;
  oft[fd].head = 0;
  oft[fd].direntry = 0;
  return 0;
}
