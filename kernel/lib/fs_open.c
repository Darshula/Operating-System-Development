#include "barelib.h"
#include "fs.h"

/*  Search for a filename  in the directory, if the file doesn't exist  *
 *  or it is  already  open, return  an error.   Otherwise find a free  *
 *  slot in the open file table and initialize it to the corresponding  *
 *  inode in the root directory.                                        *
 *  'head' is initialized to the start of the file.                     */
int32 open(char *filename) {
  uint32 file_index = 0;
  byte file_exists = 0;
  for (uint32 i = 0; i < DIR_SIZE; ++i) {
    if (fsd->root_dir.entry[i].inode_block != EMPTY) {
      byte is_filename_valid = FILENAME_LEN;
      for (byte j = 0; j < FILENAME_LEN; ++j) {
        if (filename[j] == fsd->root_dir.entry[i].name[j]) {
          --is_filename_valid;
        }
        if (filename[j] == NULL) {
          is_filename_valid -= (FILENAME_LEN - j - 1);
          break;
        }
      }
      if (!is_filename_valid) {
        ++file_exists;
        file_index = i;
        break;
      }
    }
  }
  if (!file_exists) {
    return -1;
  }

  for (uint32 i = 0; i < NUM_FD; ++i) {
    if (oft[i].state == FSTATE_OPEN && oft[i].direntry == file_index) {
      return -1;
    }
  }
  int32 filetable_free_index = -1;
  for (int32 i = 0; i < NUM_FD; ++i) {
    if (oft[i].state == FSTATE_CLOSED) {
      filetable_free_index = i;
      break;
    }
  }
  if (filetable_free_index == -1) {
    return -1;
  }

  inode_t new_inode;
  read_bs(fsd->root_dir.entry[file_index].inode_block, 0, &new_inode,
          sizeof(inode_t));

  oft[filetable_free_index].state = FSTATE_OPEN;
  oft[filetable_free_index].head = 0;
  oft[filetable_free_index].direntry = file_index;
  oft[filetable_free_index].inode = new_inode;

  return filetable_free_index;
}
