# gbamp3 - full controls

Made by halimj, (C) 2026. halimj.itch.io.

gbamp3 28.0: an iPod-style music player for the Game Boy Advance. MP3 and GAC v4 caches, a music library built on the GBA itself with album covers, playlists, search, one Stereo/Mono setting, an optional Volume Boost, and conversion between MP3 and GAC on the GBA. Hardware testing pending.

Put MP3 files, .gac caches and folders beneath /gbamp3 on the SD card. MP3 needs no conversion. GAC caches are prepared on a PC with the supplied converter (see CACHE.md). The GBA changes song files only when you ask it to (Rename, Delete or Convert, all Off unless switched on in Secret Settings); otherwise it writes only its own library, playlist and settings files in its folder /gbamp3/GBAMP3.SYS (visible on a PC; Folders and Update Library leave it out). No demo music is embedded.

## Quickstart

For everyone who wants to start listening right away, here are the basics:

- Copy gbamp3.gba to your SD card and your music into the folder /gbamp3 (subfolders are fine): MP3 files as they are, or GAC files made with the converter for the PC (it also converts FLAC, WAV, OGG, M4A and other music files, keeping their tags).
- Start gbamp3 from your flashcart, press SELECT and choose Update Library: gbamp3 reads the tags and album covers of all your songs. Run it again after adding new music. (Folders on Home works even before that.)
- Up / Down choose, A opens or plays, B goes back. Home lists Now Playing, Playlists, Folders, Search, Artists, Albums, Genres and Songs.
- Now Playing: A play / pause, Left / Right previous / next song (hold: seek), START Song Options.
- Lost the playing song? Press R (anywhere, Now Playing too): the list the music plays from opens on it; B goes back.
- SELECT opens Settings from almost any screen: Playback Mode (Normal, Repeat All, Repeat One, Shuffle), Update Library, Output (Stereo / Mono), Volume Boost.
- MP3 plays without conversion and sounds best with Output: Mono. For the best sound, also in stereo, convert your songs to GAC on a PC. Use the converter's 44.151 kHz sample rate (its default since converter 3.5): it is the recommended rate (see Audio).
- L+R locks the buttons: the screen goes black and the music keeps playing. Hold START for 1 second to unlock. Hold SELECT for 1 second instead to unlock into night mode: menus and text turn dark (light text on black, each colour's lightness inverted with its hue kept; album covers keep their colours). Night mode is saved; unlocking with START turns it off.

It is highly recommended to read the rest of this PDF: it explains every screen, playlists, search, the settings and the converter.

## Setup and supported files

- Copy gbamp3.gba to the card and start it from your flashcart: SuperCard SD, EZ-Flash Omega (from the SD card, not NOR) or EverDrive GBA, detected at start. Not yet tested on hardware.
- MP3: MPEG-1, MPEG-2 or MPEG-2.5 Layer III, 8-48 kHz, CBR/VBR, mono or stereo. GAC: version 4 caches (stereo or mono layout) at 32768 or 44150.6 (nominal 44151) samples per second. Older GAC versions show OLD GAC - RECONVERT: convert them again from the MP3.
- Storage: SD card formatted FAT16, FAT32 or exFAT, of any size up to 2 TB.
- Long file and folder names (UTF-8) are supported. Paths may be up to 255 bytes. Latin, Greek and Cyrillic letters are shown; other scripts show a placeholder.
- Tags: ID3v2.2/2.3/2.4 (all text encodings) and ID3v1 are read on the GBA; GAC files carry their tags from the converter. A missing title shows the filename without its extension; missing artist, album or genre show Unknown Artist, Unknown Album or Unknown Genre.
- MP3 covers: Update Library reads the embedded cover (ID3 APIC/PIC, JPEG) of every song that has one and shows it in Now Playing; identical pictures are read and stored once (the Album cover long scan, always On since 16.0). Pictures used (13.0): a front cover at most twice as wide as tall (or tall as wide; a banner or strip gives no cover); another picture type (back cover, artist photo) only when nearly square, and only when the album has no usable front cover. Baseline JPEG up to 256 KB and 1600x1600 pixels; PNG, progressive JPEG and larger pictures are skipped (no cover). A picture that cannot be used is not read again until its file changes. Songs without a usable picture show a grey box with a note. GAC songs show their own cover too. Covers: 64x64 pixels, up to 240 colours. After updating to v2.1, run Update Library once.

## Buttons everywhere

- Up / Down: move the selection (hold to repeat; on Home, Settings and Secret Settings from 0.4 s at 7.5 rows per second, as in the other apps, 27.1). A fresh press wraps: Up on the first entry goes to the last (on Home: from Now Playing to Songs), Down on the last goes to the first. Holding Up / Down stops at the ends.
- A: open the selected entry, or play the selected song. A acts when released. (18.0: Now Playing shows the song at once and the music starts a moment later.) A on the song with the play mark (the one that is playing or paused) opens Now Playing and continues it instead of starting it again.
- B: back one screen. B on Home does nothing. B from Now Playing into the list the music plays from selects the playing song (14.0).
- B held 1 s (18.0): straight to Home from any screen, the screens in between closed (27.0: always; before, a Secret Settings switch). Not while typing (Search, a name) or while the buttons are locked.
- Presses made while the player is busy for 1 s or more (a big folder's tags read, many songs added to a playlist) are dropped instead of acting late (18.0); B still counts. B held while a folder is being read stops the reading: the folder shows empty and B goes back.
- No screen twice (18.0): going to Now Playing, to the list R opens (also from Now Playing and the Queue's "Next from") or to the Queue while that screen is already open further back goes back to it, closing the screens above it, instead of opening it again. Going round R, A on the playing song, R ... no longer piles up screens: B then goes back as usual (before 18.0, after 8 rounds 10 B presses to Home, now 3).
- R (a short press, 17.0: from every list and from Now Playing): where the music goes on. While Play Next or queued songs wait, or one of them plays, R opens the Queue screen on the playing song (see Queue below). Otherwise R opens the list the music plays from (an album, an artist's or genre's songs, a folder, a playlist, all Songs, search results) as a new screen with the playing song selected, in the middle of the list (as near as the ends allow); in that list itself R only selects the song again. B goes back to where R was pressed. Before 17.0 a song list only selected the song when it was in that list. Music started from a title-word search: R opens its results as a list, "Search results" (the same songs in the same order; the music does not keep the typed words, so it is not the Search screen). A large folder is read first, as when it is opened from Folders (2000 songs about 2 s). When there is nothing to open, a message at the bottom says why for 1.5 s and nothing else changes: Nothing playing, Not in a list (a song played on its own from Song Options, a playlist deleted since, or library songs and search results after an Update Library). In Search and while naming, R types as before; in Secret Settings and the Yes / No questions R does nothing.
- START: Song Options for the song under the cursor, in any song list (Songs, an album, a genre, a folder, a playlist, search results); in Now Playing, for the song that is playing. On the playlist list START opens Playlist Options; on Artists, Albums, Genres (and an artist's albums) it opens the options of that artist, album or genre; on a folder in Folders, Folder Options. START does nothing on other screens.
- SELECT: Settings, from any screen except Search and naming a playlist (there SELECT types).
- L+R together: lock. The screen goes black, music keeps playing and every button is ignored until START is held 1 s (27.0: always; before, a Secret Settings switch allowed a single press), which returns to the same screen; that START press does nothing else, and buttons stay inactive until all are released. Lock is not available while typing in Search or a name.
- Locked with no music playing (paused or stopped), the GBA sleeps: it uses almost no power until START wakes and unlocks it. While music plays, the GBA rests between audio chunks to save power.
- Playback continues while you browse: leaving a folder, going back to Home or opening another playlist does not stop the music.
- With Secret Settings' Reorder menus switch On, hold A and press Up / Down to exchange adjacent rows on Home, Settings, Song Options and Playlist Options. Each of those four orders is remembered independently; Off (the default) disables only those four menus. Playlist and playlist-song A+Up/Down movement always works, even with the switch Off.
- With the switch On, A+Up on + New Playlist (last row of Playlists) puts it at the very top, A+Down puts it back at the very bottom; it never goes between playlists. Add to Playlist follows the same position. + Add Songs (last row of every playlist) moves the same way, on its own: its position is the same in every playlist.

## Home

- Initially: Now Playing, Playlists, Folders, Search, Artists, Albums, Genres, Songs. With menu reordering enabled, their positions can change without changing their actions.
- Folders shows the card as it is, with literal file names, folders first, then songs, folders alphabetical, songs by their track numbers (Settings > Folder order; Name: alphabetical). It works without a library. A folder is read once when it is opened (a folder of thousands of songs takes a few seconds while music plays; the music keeps playing).
- Artists, Albums, Genres, Songs and Search use the library. Before the first Update Library they show No music found.
- Artists opens an artist's All Songs or Albums. Albums lists songs by disc and track number. Genres lists songs by title.
- Sorting is alphabetical, ignoring case and accents (as in GBAVocab). Unknown entries sort last.
- A song list shows a play mark on the song that is playing. Long names scroll on the selected row.

## Long lists

Songs, Artists, Albums, Genres, an artist's or album's list, Folders, playlists and the playlist list (short menus such as Home and Settings stay as above):
- Holding Up / Down repeats from 0.4 s at 7.5 rows per second, the same with any music: the fastest the heaviest MP3 allows while the music keeps its full buffer. The screen shows every step whole (no half-moved rows).
- Left / Right: the list moves one page (8 rows) back / forward and the cursor stays on its row of the screen; holding repeats (2 pages per second). On the first / last page they do nothing.
- Alphabetical lists (Songs, a genre's songs, Artists, Albums, an artist's albums, Folders): hold L and press Up / Down (or hold them: 2 letters per second) to jump to the first entry of the previous / next letter, shown on the top row (near the end of the list as high as the list allows). Letters without entries are skipped; accented letters count as the base letter, digits and symbols as #, Unknown entries as ?. A fresh press on the first / last letter wraps. L + Left / Right and L alone do nothing; R alone opens the list the music plays from (Buttons everywhere); L + R still locks.
- With Show songs as: File Names (Settings), song lists show file names without .mp3 / .gac, and the Songs list is in file-name order (letters follow the file names). Folders always show file names; Now Playing, Song Info and Search's fields are unchanged.

## Now Playing

- Shows a 64x64 cover (the album cover from the library; a grey note otherwise), title, artist, album, a progress bar when the length is known, elapsed and total time, the play/pause state, the playback mode and a technical row: format, the output rate (32.8 kHz, or 44.1 kHz for a 44 kHz GAC file: see Audio), Stereo/Mono and, above 0 dB, the Volume Boost level (+3dB, +6dB or +9dB).
- A: play / pause. The icon shows what A does: pause bars while music plays, a play triangle while paused or stopped.
- Left / Right tap: previous / next song (18.0: the title changes at once with every press; only the song you stop on is opened and starts, 0.2 s after the last press, so quick skipping no longer waits for every song in between). Previous restarts the song when more than 3 seconds have played. Otherwise (17.0) it goes back to the song that played before this one: also a Play Next or queued song, and in SHUFFLE the song that really played before; up to 16 songs back since the list was started. Right then goes forward through the same songs again, and after them the music goes on as before. With no song played before in this list, Previous goes to the list's previous song as before 17.0 (on the first song: the last one in NORMAL and REPEAT ALL; it restarts the first song of a list in REPEAT ONE and at the start of a SHUFFLE pass). Right on the last song wraps to the first.
- Left / Right hold: seek 10 seconds back / forward after half a second, then every 0.3 seconds while held.
- Up / Down (Volume Boost on in Settings): raise / lower the boost one step per press: 0, +3, +6, +9 dB. Holding does not repeat and the level stops at 0 and +9 dB. With Volume Boost off, Up / Down do nothing here. The new level applies to newly decoded music: heard within about 0.4 s for GAC, 1 s for MP3 (paused: after resuming).
- START: Song Options. SELECT: Settings (Playback Mode is its first row). B: back; into the list the music plays from, on the playing song (14.0). R (17.0): the list the music plays from as a new screen, on the playing song; B returns to Now Playing.
- With nothing selected the screen reads No song selected.

## Playback modes and the queue

- The list you start a song from becomes the queue: a song list, an album, a genre, a folder (that folder only, not its subfolders), a playlist, or a search result (kept as it was when you played it). Choosing the song that is already playing, in any list, only resumes it and opens Now Playing: its queue stays.
- The playback mode (Normal, Repeat All, Repeat One, Shuffle) is set in Settings.
- NORMAL: plays to the end of the list and stops on the last song, paused at 0:00. A then starts again from the first song. Left on the first song goes to the last one.
- REPEAT ALL: wraps around. REPEAT ONE: repeats the song; Left/Right still change songs.
- SHUFFLE: plays the chosen song first, then every other song of the list exactly once in random order, then stops. A starts a new shuffle pass.
- Play Next puts a song right after the current one (the newest Play Next goes first), also in SHUFFLE. Add to Queue (17.0) puts a song after every Play Next and queued song still to come, so queued songs play in the order they were added. Together at most 32 songs wait. They are kept across an ordinary restart, but either Secret Settings deletion discards them. Missing files are dropped. After them, the list you started from continues with the song after the one that played before them (as other players do).

## Queue (17.0)

- Opened with R while Play Next or queued songs wait or one of them plays (R otherwise opens the list the music plays from). Top to bottom: the songs that played before (grey, up to 16 since the list was started), the playing song (play mark, selected when the screen opens), the songs Right goes forward through again (after Left), the Play Next and queued songs in the order they will play, then a row "Next from: " and the name of the list the music goes back to (folder, album, playlist, Songs, Search results; "(shuffled)" in SHUFFLE), followed by that list's songs from where it continues, to its end (none in SHUFFLE, whose next songs are not fixed). The list's songs are read as they come into view, as in the list itself.
- A on a song: it plays now and Now Playing opens. A song that played before: the music goes back to it (as Left). A waiting song: the waiting songs before it are dropped. A song of the list: it plays from there and the waiting songs still play after it. A on the playing song: Now Playing.
- A on "Next from": that list opens on the song it goes on from; B comes back.
- Hold A and press Up / Down (25.0) on a waiting song (Play Next or queued): it moves one place up or down and the cursor moves with it; the waiting songs play in the new order (kept across a restart). They move among themselves only: not above the playing song, not below "Next from". The songs that played, the playing song and the list's songs below "Next from" do not move.
- START: Song Options of that song (with Add List to Playlist: the Queue's songs). On a waiting song (Play Next or queued, 22.0) Song Options also has Remove from Queue, right below Song Info: the song leaves the queue and the cursor stays where it was; the music is not touched. START on the "Next from" row while songs wait (22.0): Clear Queue? (No first); Yes removes every waiting song and the music goes on from its list. B goes back. The screen follows the music while it is open (a song ends: the next one is marked).
- When the last Play Next or queued song has played, the music is back in its list: R opens the list again.

## Song Options

- Play, Play Next, Add to Queue, Add to Playlist, Add List to Playlist (17.0, when opened from a list), Song Info. Opened from a playlist: also Remove from Playlist. Opened on the Queue screen from a waiting song (22.0): also Remove from Queue, right below Song Info (it does not move with Reorder menus).
- For the song that is playing: Play / Pause replaces Play, and Play Next and Add to Queue are hidden. Add to Queue always stays right below Play Next: with Reorder menus On it moves with Play Next and cannot be moved alone. Remove from Playlist appears only when opened from a playlist; each action retains its meaning after a reorder.
- Song Info: Title, Artist, Album, Genre, Filename, Format (for MP3 with the bitrate, e.g. MP3, 320 kbps, or MP3, VBR), Sample Rate, Stereo/Mono.
- Add to Playlist lists your playlists and + New Playlist, which creates a playlist and adds the song in one step. Opened from a song in a playlist, that playlist is left out.
- Add List to Playlist (17.0; right below Add to Playlist, it moves with it with Reorder menus On): every song of the list Song Options was opened from, in the list's order, to a playlist or a new one (an album's, artist's or genre's songs, a folder's own songs without its subfolders, a playlist, Songs, search results). On the Queue screen: the Queue's songs above "Next from" (those that played, the playing one, and the Play Next and queued songs). A progress line shows while they are added, B stops it. From a playlist, that playlist is left out. Not offered from Now Playing (no list there: R opens it).
- Rename (Secret Settings > Edit files On): type a new file name; the extension (.mp3 / .gac) stays. Delete (Edit files On): asks for confirmation, No first. See File operations below.
- Convert to GAC / Convert to MP3 (Secret Settings > Conversion MP3>GAC / GAC>MP3), after Song Info, for a song of that type. See Conversion below.

## Album, artist, genre and folder options

- START on an album, artist or genre (in Albums, Artists, Genres, or an artist's albums) or on a folder in Folders opens its options: Play, Shuffle Play, Play Next, Add to Queue, Add to Playlist, Info.
- Play: plays all its songs from the first (a folder: only the songs directly in it, not its subfolders). Shuffle Play: sets the playback mode to Shuffle and starts with a random song.
- Play Next: puts all its songs (up to 32 waiting songs in total) after the current song, in their order. Add to Queue: puts them after every song still to come, in their order. With nothing playing either plays them.
- Add to Playlist: adds all its songs to a playlist or a new one; a progress line shows while they are added, B stops it.
- Info: name, number of songs, total length, and the number of albums (artist, genre) or the folder path.
- Rename (Edit files On): folders rename the folder; albums, artists and genres write the new name into the tags of all their songs (see File operations). Delete (Edit files On) deletes all their song files.
- Convert to GAC / MP3 (Conversion On), after Info: converts all their songs of that type; a folder includes its subfolders. See Conversion below.

## Playlists

- The playlist list ends with + New Playlist, below a thin grey line. Names must not be empty or repeat an existing name (ignoring case and accents); up to 63 bytes.
- A opens a playlist; A on a song plays the playlist from that song.
- Every playlist ends with + Add Songs, below a thin grey line. A on it opens Search (every song while nothing is typed; the header says Add Songs): START + A adds the selected song to the playlist ("Added") and Search stays open for more; B with nothing typed, or START + B, goes back to the playlist, which shows the new songs at its end.
- Hold A and press Up / Down to move the selected song or playlist (songs and playlists never pass + Add Songs or + New Playlist).
- START on a song in a playlist: Song Options, including Remove from Playlist.
- START on the playlist list: Playlist Options with Play, Shuffle Play, Play Next, Add to Queue, Info, Convert to GAC / MP3 (Conversion On), Rename and Delete Playlist. Rename and Delete Playlist do not depend on the Secret Settings switches. Delete asks for confirmation; No is selected first.
- There is no limit on the number of playlists or songs. A song whose file is missing is not shown (a moment after the list appears: the files are checked while it is shown) and skipped during playback; Update Library removes it from the playlist (only a file that is really gone: never because the card could not be read). A song renamed or moved on a computer counts as gone (renamed or moved in gbamp3, it stays). Update Library also gives playlist songs the title and artist their files now have (26.0: tags changed on a computer).

## Search

- Type with the GBAWriter controls below. Results update while you type, ignoring case and accents and leading spaces. Song Title finds any word start ("clack" finds "Click Clack", each song once; words end at spaces and punctuation, not apostrophes; first 32 words); Filename, Album and Artist find the start of the name.
- The field searched is set in Settings. Word search needs one Update Library with v1.2; until then Song Title matches title starts.
- START + Up / Down: move in the results. START + L / R: page up / down. START + Left / Right: move the text cursor.
- START alone (pressed and released with no other button): Song Options for the selected result. START + SELECT does the same.
- START + A: play the selected result (the results become the queue). START + B: back to Home.
- Releasing START after START + another button does nothing more, also when the screen has changed (for example to Now Playing after START + A).
- B alone deletes a character. Search keeps its text and position when you come back from Song Options or Now Playing.
- Opened from + Add Songs in a playlist (header Add Songs): START + A adds the selected song to that playlist instead of playing it; B with nothing typed or START + B goes back to the playlist.

## Typing (GBAWriter input)

- Hold a direction, then press B / A / R for its first / second / third letter: Up a b c, Right h i j, Down n o p, Left t u w. Hold L as well for the second layer: Up d e f, Right k l m, Down q r s, Left x y z.
- Keep Right held and press R twice for g; keep Left held and press R twice for v.
- A alone: space. B alone: delete. A short R press arms Shift for one letter; holding R alone turns Caps on; another R press turns it off.
- SELECT alone types a period; keep SELECT held and press Up/Down for digits, R/L for , ' " : ! ?, Right/Left for ( ) / ; @ # % & _ + = -.
- Accents: hold SELECT, then type the letter; or keep the letter's buttons held and press SELECT. Press the letter button again to cycle the accents.
- Top right: the held direction's letter group and Shift/Caps, each in a fixed place.
- Naming a playlist: START + A saves, START + B cancels.

## Settings

- SELECT opens Settings from any screen except Search and naming a playlist. B returns to the screen you came from.
- Playback Mode (first row): Normal, Repeat All, Repeat One, Shuffle; A changes it.
- Update Library: scans every folder under /gbamp3 and rebuilds the library on the GBA. Manual only; playback stops while it runs. Unchanged files reuse their stored tags and covers. Modeled SD card: about 60 ms per song plus 0.5-5 s per album cover (per different picture; a larger picture may take up to 13 s); libraries older than v2.1 are not used. The first Update Library after 13.0 reads the tags of songs with pictures and every cover again.
- Convert all (only while Secret Settings > Conversion is on and the library has a song to convert): converts every song of that type. See Conversion below.
- Output: Stereo (default) or Mono, for MP3 and GAC alike.
- Volume Boost: Off (default) or On. On starts at 0 dB; set the level with Up / Down in Now Playing. Turning it off returns to 0 dB. Loud peaks are softened by a limiter instead of clipping; quiet recordings gain the most.
- Search Field: Song Title, Filename, Album or Artist.
- Show songs as: Titles (default) or File Names; A changes it. Applies to every song list (Songs, a genre's, artist's or album's songs, Search results, playlists); the Songs list is sorted by file name with File Names.
- Folder order (20.0: in Settings, above About; before in Secret Settings): Track number (default) / Track (Library) / Name; A changes it. The music keeps playing. Track number: in Folders, the songs of a folder are listed by the disc and track numbers in their tags (MP3: ID3v2 TRCK / TPOS; GAC: the converter's track and disc; 17.0: not the old ID3v1 tag at the end of a file, whose song sorts with those without a track number); songs without a track number follow, alphabetically. Subfolders stay alphabetical. The tags are read when the folder is opened, so no Update Library is needed, but opening takes longer: 2000 songs about 8 s instead of 3 s with nothing playing, and about 65 s instead of 25 s while a 320 kbps MP3 plays (measured on the emulator; an album folder of 20 songs: about half a second more). Playing a folder, Next / Previous and R follow the same order. The letter steps (L + Up / Down) work only with Name. Track (Library) (17.0): the same order, but the track and disc numbers come from the library Update Library built, which is faster: 2000 songs about 6.5 s with nothing playing and 50 s while a 320 kbps MP3 plays. Songs the library does not hold (added since the last Update Library, or whose file size changed since) are read from their tags, as with Track number. A song retagged on a computer without its file size changing keeps its old place until the next Update Library. Update Library itself takes no longer. Name: every entry alphabetical, as before 16.0.
- About: eight pages, Left / Right to move (no wrap: Right on the last page and Left on the first do nothing): version and contact, a control summary, the license, the parts made by others (MP3 decoder, SD card and files, text and fonts) with their licenses, notes, and Secret Settings. On page 8 press A to open Secret Settings; the music stops.

## Secret Settings and deletion

- Opening Secret Settings (About page 8, A) stops the music; press A in Now Playing to continue afterwards.
- 27.0: six rows, in this order. Auto-update library, Show Songs, Hold START to unlock and Hold B for Home are no settings any more: every song (MP3 and GAC) is listed, Update Library runs only when chosen, START is held 1 s to unlock and B held 1 s goes Home. On the first start of 27.0, a card saved with only MP3 or only GAC runs Update Library once, so every song is listed again; a card with only Rename files or only Delete files On gets Edit files On.
- Folder file extension: On (default) / Off; A changes it. Off: Folders shows song names without .mp3 / .gac (the other lists never show them).
- Reorder menus (A+DPAD): Off / On. A toggles it; default Off. The four independent orders are stored with configuration. Playlist/song swapping does not depend on this switch.
- Edit files: Off (default) / On. On adds Rename and Delete to Song Options and to album, artist, genre and folder options (27.0: one switch; before, Rename files and Delete files).
- Conversion: Off (default) / MP3>GAC / GAC>MP3; A changes it. MP3>GAC adds Convert to GAC, GAC>MP3 adds Convert to MP3, wherever there is a song to convert: Song Options, album, artist, genre, folder and playlist options, and Settings > Convert all.
- Delete configuration: first A replaces that row with Sure?; a second A executes. B, moving away, or A+B cancels the question and stays in Secret Settings. This removes only /gbamp3/GBAMP3.SYS/STATE0.DAT, STATE1.DAT, QUEUE0.DAT and QUEUE1.DAT. The current song and Play Next are discarded; settings and menu orders reset to defaults. Playlist and music files remain.
- Delete library index: the same confirmation and cancellation rules. This removes only /gbamp3/GBAMP3.SYS/LIB0.IDX, LIB1.IDX, QUEUE0.DAT and QUEUE1.DAT. The current song and Play Next are discarded; unrelated settings and menu orders are saved. After restarting, use Update Library to restore library browsing. Folder browsing and playlists remain available.
- On success, the app says `Deletion succeeded. Restart system now.` No button works until you physically restart. A failure or partial removal instead says `Deletion failed. Restart system now.` and also locks the app; it never claims success. Missing files count as already absent. On a partial failure an older surviving slot may load after restart: inspect the card before retrying. The GBAMP3.SYS folder, music, GAC, playlist and unlisted files are never deletion targets.

## Conversion (Secret Settings > Conversion)

- Convert asks first: the number of songs, about how long it takes, and "Replaces the originals. OK?"; No is selected.
- Yes stops the music and converts the songs one after another. The screen shows the song (n of m), its progress and the time left. B cancels: the song being converted is dropped, the songs done stay converted. L+R turns the screen off, START turns it on again; the conversion goes on meanwhile.
- Each new file is written under a temporary name and read back and checked; only then does it take the song's name (song.gac for song.mp3 and the other way round), and the original is deleted. Playlists and Play Next follow to the new file. If a file of the new name exists already, the song is skipped and nothing is overwritten. Afterwards Update Library runs; the message says how many songs were converted (and failed or were skipped).
- To continue after cancelling, convert again: the songs done are of the other type now.
- MP3 > GAC: a GAC v4 cache at 32768 Hz (stereo layout) with the song's tags and cover, about 9 times as long as the song (a 4-minute song: about 36 minutes).
- GAC > MP3: an MP3 at 32000 Hz, 128 kbps joint stereo, with an ID3v2.4 tag (title, artist, album, album artist, genre, track, disc) and the cover, about 10 times as long as the song (a 4-minute song: about 41 minutes). Encoder: shine (LGPL 2.0).

## File operations (Edit files On)

- Renaming or deleting stops the music and forgets the current song (Play Next stays), then runs Update Library.
- Rename: names must not be empty, repeat a name in the same folder, or contain \ / : * ? " < > |. A renamed song or folder keeps its place in every playlist and in Play Next.
- Rename an album, artist or genre: the new name (up to 95 bytes, genre 63) is written into the album, artist or genre tag of every song in it: the ID3v2 tag of MP3s (other tag fields, pictures and the audio stay as they are; a song without an ID3v2 tag gets one) and the metadata of GAC files. Renaming Unknown Album, Artist or Genre names the songs without that tag. When the new name does not fit in a tag's free space the song file is written again (as NAME.tmp, replacing the original only when complete). A few rare tag kinds are left unchanged; the message then says how many songs were renamed.
- Delete removes the song files from the card; there is no undo. A deleted song is removed from its playlists by the Update Library that follows. Folder Delete removes the songs directly in the folder and then the folder itself if nothing else is left in it (subfolders and other files are kept).

## What is remembered

- Saved on the card: the last song, the playback mode, Stereo/Mono, the search field, Volume Boost (on/off and level), the four menu orders and enable switch, the Secret Settings switches, the Play Next songs, and playlists. At startup the last song is shown paused at 0:00 unless configuration or library index was deleted.
- Not saved: the playing position and whether music was playing.
- Changes (Settings included) are written about two seconds later, while paused or when the audio buffer is full. A write-protected card still plays; changes are simply not kept.

## Audio

- MP3 plays at 32768 Hz in Stereo and Mono, signed 8-bit: one sample per cycle of the GBA's 32.768 kHz output, like 32768 Hz GAC. At the lower rates of v0.9.9-v1.0 MP3 could turn screechy after a seek, pause or song start on real hardware. Stereo keeps 4 of the 32 frequency bands (up to about 2.8 kHz at 44.1 kHz; 8 of 32 at 16-24 kHz, the same range). In Mono, MP3s at 32-48 kHz keep 8 of the 32 frequency bands instead of 6 (7 at 48 kHz): up to about 5.5 kHz at 44.1 kHz (before: 4.1 kHz), 5.2 kHz at 48 kHz, 4 kHz at 32 kHz. Constant-bitrate files above 256 kbps keep 6 bands so the heaviest files stay within the CPU. GAC plays at its cache rate (32768 or 44150.6 Hz) with noise-shaped 8-bit output; Mono plays the stored mid channel.
- Recommended GAC rate: 44.151 kHz, the converter's default since converter 3.5. It keeps more of the treble. 32.768 kHz GAC still plays; it is the rate of the GBA's own sound output, so its samples all last the same time, while at 44.1 kHz the GBA holds samples for unequal times (its output then runs at 65.536 kHz), which adds faint extra tones far below the music (measured in a simulation of the GBA's output: about -43 to -50 dB in a quiet test piece). In listening tests the 8-bit hiss mattered far more, and converter 3.5 lowers it for quiet songs at both rates. The converter switches a saved 32.768 kHz choice to 44.151 kHz once; choose 32.768 kHz again if you prefer it.
- Quiet songs are made louder (converter 3.5): the GBA plays 8-bit sound, so a quiet song uses only a few of its 256 volume steps and hisses in calm parts. The converter raises such a song until its loudest moment is just below the maximum (at most +24 dB). Songs that are already loud, which is most music, stay exactly as they are; the hiss of a very quiet recording drops by up to about 20 dB. Command line: --no-normalize keeps every song's loudness.
- 44.1 kHz on the screen (21.0): the GBA makes its sound rates by dividing its 16.78 MHz clock by a whole number, and 44100 Hz (CD quality) is not one of them. A 44 kHz GAC file is made at the nearest one, 44150.6 Hz (0.1 % away; pitch and speed are right), and Now Playing and Song Info show it as 44.1 kHz (before: 44.2 kHz).
- An unreadable or invalid song shows an error on Now Playing; other songs remain playable.
- About 0.3 s (GAC 44 kHz) to 0.8 s (MP3) of audio is buffered and topped up before playlist writes. If a slow card empties it, output pauses briefly and resumes.

## Qualification limits

Host tests run the production library, folder, queue, playlist, settings and text code on real FAT images. Exact-ROM tests require an external mGBA build and model the SD driver, decoder and audio interrupt with emulated button presses. Neither is physical Supercard, headphone-listening or electrical card validation. See the Build the ROM section of the README for the commands; this is not a guarantee for arbitrary files or cards.

## About / licence

gbamp3 26.0. Copyright (C) 2026 halimj. halimj.itch.io.

gbamp3 is free software, licensed under the GNU General Public License version 3 or later (GPL-3.0-or-later), with an additional permission for linking with the Helix MP3 decoder (the text is in NOTICES.md). The Helix MP3 decoder is licensed under the RealNetworks Public Source License 1.0. No warranty: gbamp3 is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY.

Source code: github.com/Xinon232/gbamp3

Credits:

- Helix DNA Client technology included. Copyright (c) RealNetworks, Inc., 1995-2002. All rights reserved. Helix MP3 decoder by Jon Recker and Ken Cooke, via Phil Schatzmann's arduino-libhelix: RPSL 1.0.
- SuperFW SD card driver, text renderer and fonts (UNSCII, GNU Unifont): David Guillen Fandos, GPL-3.0-or-later.
- EZ-Flash Omega and EverDrive GBA SD drivers (gbaSD): halimj, GPL-3.0-or-later; the EverDrive code after edio-gba by krikzz (MIT), the Omega driver after the EZ-Flash Omega kernel (Apache-2.0).
- FatFs: ChaN, BSD-style licence.
- GBAWriter input engine and GBAVocab accent folding: halimj, GPL-3.0-or-later.
- shine MP3 encoder: Gabriel Bouvigne, Pete Everett, Romain Beauxis and contributors, LGPL-2.0.
- Built with devkitPro / devkitARM.
