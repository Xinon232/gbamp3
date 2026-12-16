/* halimj, 2026. GPL-3.0-or-later with the additional permission described in NOTICES.md (linking with the Helix MP3 decoder). Persistent application state (STATE0/1.DAT). */
#pragma once
#include <stdint.h>
#include "queue.h"
#include "menu_order.h"
struct AppState {
 uint8_t stereo,search_field,mode,has_song;
 char last_song[STORAGE_PATH];
 struct QueueSource queue;
 uint32_t queue_index;
 uint8_t boost_on,boost_level;          /* v0.9.5 Volume Boost: switch, level 0..3 */
 uint8_t night;                         /* 28.0: STATE_NIGHT_ON night mode (v1.5 - 26.x: Auto-update library, 0 / 1; was padding: 0) */
 uint8_t song_files;                    /* v1.6: Show songs as: 0 Titles, 1 File Names (was padding: 0) */
 struct MenuOrder menus;                 /* v1.3: independent stable-ID menu orders */
 /* v1.8 Secret Settings, in what was struct padding (0 in older files):
  * Show Songs 0 MP3 + GAC, 1 only MP3, 2 only GAC; + New Playlist on top;
  * letter box off. */
 uint8_t song_types,new_playlist_top,flags;   /* new_playlist_top: bit 0 New Playlist on top, v2.2: bit 1 Hold START to unlock Off (clear, the default and in older files: On), 11.0: bit 2 + Add Songs on top of playlists, 12.0: bit 3 Album cover long scan On (13.1: set by default and once in older files, see bit 5), bit 4 the library's covers were built with the long scan (bit 3 != bit 4: the next Update Library rebuilds every cover), 13.1: bit 5 the long scan was switched On once; flags: bit 0 letter box off, v1.9: bit 1 Rename files on, bit 2 Delete files on; bit 7 (11.0) Hold START to unlock was reset to On once (v2.2 test build: Hold START to unlock on; cleared on loading by 10.0) */
};
#define STATE_HOLD_RESET_DONE 0x80u
#define STATE_NIGHT_ON 2u   /* 28.0: night (older files hold 0 or 1 there: day) */
/* 13.1: new_playlist_top bits 3 (Album cover long scan) and 5 (it was
 * switched On once: the default is On, older settings get it On once). */
#define STATE_LONG_SCAN 0x08u
#define STATE_LONG_SCAN_DONE 0x20u
#define STATE_NPT_DEFAULT (STATE_LONG_SCAN|STATE_LONG_SCAN_DONE)
/* 16.0 Secret Settings, new_playlist_top bits 6-7 (0 in older files: the defaults):
 * Folder order Name (clear: Numbers), Folder file extension Off (clear: On). */
#define STATE_FOLDER_NAME 0x40u
#define STATE_FOLDER_NO_EXT 0x80u
/* 17.0 Folder order Track (Library): flags bits 3-4 both set (the former Letter
 * Box bits; Name, new_playlist_top bit 6, wins over it). */
#define STATE_FOLDER_LIBRARY 0x18u
/* Defaults on missing/corrupt files. Returns 1 when a saved state was read. */
int state_load(struct AppState *s);
/* Two-slot write: the newer copy is only replaced after the other is committed. */
int state_save(const struct AppState *s);
/* Removes exactly the two STATE and two QUEUE slots; missing files count as
 * absent, any other unlink error is failure. Caller must first stop stale
 * in-memory writes, and must not report success if this returns nonzero. */
int state_delete_configuration(void);
/* Play Next list (v0.9.5): QUEUE0/1.DAT, two slots like the state file.
 * "GBAPN001", u32 generation, u32 flags (bit 0: the current song came from
 * Play Next), u32 count (0..32), the current path (NUL-terminated, only with
 * bit 0), count NUL-terminated paths in play order, FNV-1a32 of all before.
 * Streams straight from/to the queue's own arrays. */
int pn_save(void);
/* Remove both persisted Play Next slots without changing settings or playlists.
 * The caller clears the in-memory queue before invoking this. */
int pn_delete(void);
/* Loads the newer valid slot into the queue arrays (after queue_set):
 * returns the entry count (0 on missing/corrupt files), *on = flag bit 0. */
unsigned pn_load(unsigned *on);
