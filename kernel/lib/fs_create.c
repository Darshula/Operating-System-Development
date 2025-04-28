#include <barelib.h>
#include <fs.h>

extern fsystem_t *fsd;

#include "bareio.h"

/*  Search for 'filename' in the root directory.  If the  *
 *  file exists,  returns an error.  Otherwise, create a  *
 *  new file  entry in the  root directory, a llocate an  *
 *  unused  block in the block  device and  assign it to  *
 *  the new file.                                         */
int32 create(char *filename) {
  if (fsd->root_dir.numentries == DIR_SIZE) {
    return -1;
  }
  for (uint32 i = 0; i < fsd->root_dir.numentries; ++i) {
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
      return -1;
    }
  }

  uint32 new_block_index = -1;
  for (uint32 i = 0; i < MDEV_NUM_BLOCKS; ++i) {
    if (getmaskbit_fs(i) == 0) {
      new_block_index = i;
      setmaskbit_fs(i);
      write_bs(BM_BIT, 0, fsd->freemask, fsd->freemasksz);
      break;
    }
  }

  if (new_block_index == -1) {
    return -1;
  }

  dirent_t new_entry;
  new_entry.inode_block = new_block_index;

  byte null_character_found = 0;

  for (int i = 0; i < FILENAME_LEN; ++i) {
    if (null_character_found) {
      new_entry.name[i] = NULL;
    } else {
      if (filename[i] == NULL) {
        ++null_character_found;
      }
      new_entry.name[i] = filename[i];
    }
  }

  fsd->root_dir.entry[fsd->root_dir.numentries] = new_entry;
  ++fsd->root_dir.numentries;

  inode_t new_inode;
  new_inode.id = new_block_index;
  new_inode.size = 0;
  for (int i = 1; i < INODE_BLOCKS; ++i) {
    new_inode.blocks[i] = EMPTY;
  }

  write_bs(new_inode.id, 0, &new_inode, sizeof(inode_t));

  write_bs(SB_BIT, 0, fsd, sizeof(fsystem_t));

  return 0;
}
