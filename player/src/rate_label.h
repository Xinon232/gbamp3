/* halimj, 2026. GPL-3.0-or-later.
 * 21.0: the rate shown for a song. A "44 kHz" GAC file plays at 44150.6 Hz
 * (the GBA's clock / 380; 44100 Hz itself is not a whole divider), which
 * rounds to "44.2 kHz" and puzzled people: it is shown as the CD rate it
 * stands for, 44.1 kHz (pitch and speed are right; the converter made the
 * file at 44150.6 Hz). Everything else is shown as it is. */
#ifndef GBAMP3_RATE_LABEL_H
#define GBAMP3_RATE_LABEL_H
static inline unsigned rate_label_hz(unsigned hz){return (hz>44100u&&hz<44200u)?44100u:hz;}
#endif
