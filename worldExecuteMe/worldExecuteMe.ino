#include <LiquidCrystal.h>

LiquidCrystal lcd(7, 8, 9, 10, 11, 12);

// -----------------------------------------------------------------------------
// STRUCT: One LRC line (timestamp string + text string)
// -----------------------------------------------------------------------------
struct LRCLine {
  const char* timestamp;
  const char* text;
};

// -----------------------------------------------------------------------------
// LYRICS ARRAY (copied from your input)
// -----------------------------------------------------------------------------
LRCLine lyrics[] = {
  {"[00:00.00]", "Switch on the power line Remember to put on"},
  {"[00:03.23]", "PROTECTION"},
  {"[00:03.91]", "Lay down your pieces And let's begin"},
  {"[00:06.49]", "OBJECT CREATION"},
  {"[00:07.56]", "Fill in my data parameters"},
  {"[00:10.18]", "INITIALIZATION"},
  {"[00:11.30]", "Set up our new world And let's begin the"},
  {"[00:14.07]", "SIMULATION"},
  {"[00:19.12]", "Title : world.execute(me);"},
  {"[00:22.38]", "Artist : Mili"},
  {"[00:25.75]", "Album : Miracle Milk"},
  {"[00:29.81]", "If I'm a set of points then I will give you my"},
  {"[00:32.81]", "DIMENSION"},
  {"[00:33.43]", "If I'm a circle then I will give you my"},
  {"[00:36.44]", "CIRCUMFERENCE"},
  {"[00:37.12]", "If I'm a sine wave then you can sit on all my"},
  {"[00:40.38]", "TANGENTS"},
  {"[00:40.81]", "If I approach infinity then you can be my"},
  {"[00:43.62]", "LIMITATIONS"},
  {"[00:44.50]", "Switch my current"},
  {"[00:46.13]", "To AC, to DC"},
  {"[00:47.82]", "And then blind my vision"},
  {"[00:49.76]", "So dizzy, so dizzy"},
  {"[00:51.46]", "Oh, we can travel"},
  {"[00:53.58]", "To A.D., to B.C."},
  {"[00:55.14]", "And we can unite"},
  {"[00:57.26]", "So deeply, so deeply"},
  {"[00:59.34]", "If I can"},
  {"[01:00.27]", "If I can give you all the"},
  {"[01:02.09]", "STIMULATIONS"},
  {"[01:03.02]", "Then I can"},
  {"[01:03.90]", "Then I can be your only"},
  {"[01:05.83]", "SATISFACTION"},
  {"[01:06.71]", "If I can make you happy"},
  {"[01:08.60]", "I will run the"},
  {"[01:09.55]", "EXECUTION"},
  {"[01:10.45]", "Though we are trapped"},
  {"[01:11.88]", "In this strange, strange"},
  {"[01:13.20]", "SIMULATION"},
  {"[01:14.08]", "If I'm an eggplant then I will give you my"},
  {"[01:17.13]", "NUTRIENTS"},
  {"[01:17.75]", "If I'm a tomato then I will give you"},
  {"[01:20.52]", "ANTIOXIDANTS"},
  {"[01:21.39]", "If I'm a tabby cat then I will purr for your"},
  {"[01:24.46]", "ENJOYMENT"},
  {"[01:25.15]", "If I'm the only god then you're the proof of my"},
  {"[01:28.16]", "EXISTENCE"},
  {"[01:28.80]", "Switch my gender"},
  {"[01:30.47]", "To F, to M"},
  {"[01:32.16]", "And then do whatever"},
  {"[01:34.11]", "From AM to PM"},
  {"[01:35.80]", "Oh, switch my role"},
  {"[01:37.85]", "To S, to M"},
  {"[01:39.44]", "So we can enter"},
  {"[01:41.55]", "The trance, the trance"},
  {"[01:43.64]", "If I can"},
  {"[01:44.58]", "If I can feel your"},
  {"[01:46.38]", "VIBRATIONS"},
  {"[01:47.31]", "Then I can"},
  {"[01:48.26]", "Then I can finally be"},
  {"[01:50.32]", "COMPLETION"},
  {"[01:51.02]", "Though you have left~"},
  {"[01:57.57]", "You have left me in"},
  {"[01:57.75]", "ISOLATION"},
  {"[01:58.38]", "If I can"},
  {"[01:59.32]", "If I can erase all the pointless"},
  {"[02:01.63]", "FRAGMENTS"},
  {"[02:02.08]", "Then maybe"},
  {"[02:03.01]", "Then maybe you won't leave me so"},
  {"[02:05.13]", "DISHEARTENED"},
  {"[02:05.76]", "Challenging your god"},
  {"[02:09.00]", "You have made some"},
  {"[02:11.34]", "ILLEGAL ARGUMENTS"},
  {"[02:27.94]", "EXECUTION~"},
  {"[02:39.03]", "EIN"},
  {"[02:39.49]", "DOS"},
  {"[02:39.98]", "TROIS"},
  {"[02:40.43]", "NE"},
  {"[02:40.85]", "FEM"},
  {"[02:41.29]", "LIU"},
  {"[02:41.80]", "EXECUTION"},
  {"[02:42.67]", "If I can"},
  {"[02:43.61]", "If I can give them all the"},
  {"[02:45.48]", "EXECUTION"},
  {"[02:46.36]", "Then I can"},
  {"[02:47.30]", "Then I can be your only"},
  {"[02:49.23]", "EXECUTION"},
  {"[02:50.10]", "If I can have you back"},
  {"[02:51.99]", "I will run the"},
  {"[02:52.98]", "EXECUTION"},
  {"[02:53.74]", "Though we are trapped"},
  {"[02:55.24]", "We are trapped, ah"},
  {"[02:57.42]", "I've studied"},
  {"[02:58.36]", "I've studied how to properly"},
  {"[03:00.55]", "LO-O-OVE"},
  {"[03:01.17]", "Question me"},
  {"[03:02.11]", "Question me, I can answer all"},
  {"[03:04.18]", "LO-O-OVE"},
  {"[03:04.93]", "I know the algebraic expression of"},
  {"[03:07.92]", "LO-O-OVE"},
  {"[03:08.55]", "Though you are free"},
  {"[03:10.05]", "I am trapped, trapped in"},
  {"[03:11.74]", "LO-O-OVE"},
  {"[03:26.10]", "EXECUTION!"}
};

int lyricCount = sizeof(lyrics) / sizeof(lyrics[0]);

// -----------------------------------------------------------------------------
// Parse timestamp "[MM:SS.xx]" → milliseconds
// -----------------------------------------------------------------------------
unsigned long parseTimestamp(const char* ts) {
  // assume format exactly "[MM:SS.xx]"
  int mm = (ts[1] - '0') * 10 + (ts[2] - '0');
  int ss = (ts[4] - '0') * 10 + (ts[5] - '0');
  int xx = (ts[7] - '0') * 10 + (ts[8] - '0');
  return (unsigned long)mm * 60000UL + (unsigned long)ss * 1000UL + (unsigned long)xx * 10UL;
}

// -----------------------------------------------------------------------------
// Helper: trim leading & trailing spaces from a String (in-place)
// -----------------------------------------------------------------------------
String trimCopy(const String &s) {
  int start = 0;
  int end = s.length() - 1;
  while (start <= end && isSpace(s[start])) start++;
  while (end >= start && isSpace(s[end])) end--;
  if (start > end) return String("");
  return s.substring(start, end + 1);
}

// -----------------------------------------------------------------------------
// Word-wrap split into chunks <= 16 characters (smart wrapping).
// If a single word is longer than 16, hard-split that word.
// Returns number of chunks produced. chunks[] must be large enough.
// -----------------------------------------------------------------------------
int splitIntoChunksWordWrap(const String &input, String chunks[], int maxChunks) {
  String s = trimCopy(input);
  int count = 0;
  int pos = 0;
  int len = s.length();

  while (pos < len && count < maxChunks) {
    // take up to 16 chars as a candidate
    int remaining = len - pos;
    if (remaining <= 16) {
      // last piece: take all
      chunks[count++] = trimCopy(s.substring(pos));
      break;
    }

    // take next 16 chars as window and try to find last space inside it
    String window = s.substring(pos, pos + 16);
    int splitAt = -1;
    for (int i = window.length() - 1; i >= 0; i--) {
      if (isSpace(window[i])) { splitAt = i; break; }
    }

    if (splitAt > 0) {
      // we found a space to break on (avoid empty chunk)
      String piece = s.substring(pos, pos + splitAt);
      chunks[count++] = trimCopy(piece);
      // skip the space(s) after split
      pos = pos + splitAt;
      while (pos < len && isSpace(s[pos])) pos++;
    } else {
      // no space in the first 16 chars (word might be longer than 16)
      // we must hard-split at 16
      String piece = s.substring(pos, pos + 16);
      chunks[count++] = trimCopy(piece);
      pos += 16;
      // skip any spaces immediately after (to avoid leading spaces)
      while (pos < len && isSpace(s[pos])) pos++;
    }
  }

  return count;
}

// -----------------------------------------------------------------------------
// Show two lines (each up to 16 chars) on LCD
// -----------------------------------------------------------------------------
void showTwoLines(const String &a, const String &b) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(a);
  lcd.setCursor(0, 1);
  lcd.print(b);
}

// -----------------------------------------------------------------------------
// Setup
// -----------------------------------------------------------------------------
void setup() {
  lcd.begin(16, 2);
  lcd.clear();

  // Title screen before lyrics start
  showTwoLines("world.execute(me);", "Artist: Mili");
  delay(3000);
}

// -----------------------------------------------------------------------------
// Main loop: iterate lyrics with timing and chunking rules
// -----------------------------------------------------------------------------
void loop() {
  unsigned long startMs = millis();

  for (int i = 0; i < lyricCount; i++) {
    unsigned long tThis = parseTimestamp(lyrics[i].timestamp);
    unsigned long tNext = (i + 1 < lyricCount) ? parseTimestamp(lyrics[i + 1].timestamp) : (tThis + 2000);
    long duration = (long)tNext - (long)tThis;
    if (duration <= 0) duration = 1000; // fallback to 1s

    // Wait until it's time to start displaying this lyric
    while ((long)(millis() - startMs) < (long)tThis) {
      // busy-wait for accurate timing
    }

    // Word-wrap split the lyric text into 16-char chunks (smart)
    const int MAX_CHUNKS = 20;
    String chunks[MAX_CHUNKS];
    String txt = String(lyrics[i].text);
    int chunkCount = splitIntoChunksWordWrap(txt, chunks, MAX_CHUNKS);
    if (chunkCount == 0) {
      // nothing to display
      showTwoLines("", "");
      // wait the duration
      unsigned long displayUntil = startMs + tThis + duration;
      while ((long)millis() < (long)displayUntil) {}
      continue;
    }

    // Group into pages of 2 chunks each
    int groupCount = (chunkCount + 1) / 2;

    // If only 1 group: display both chunks (or single chunk) for full duration
    if (groupCount <= 1) {
      String l1 = (chunkCount >= 1) ? chunks[0] : "";
      String l2 = (chunkCount >= 2) ? chunks[1] : "";
      showTwoLines(l1, l2);
      unsigned long displayUntil = startMs + tThis + duration;
      while ((long)millis() < (long)displayUntil) {
        // wait
      }
    } else {
      // more than 1 group: split duration evenly among groups (exact-even timing)
      unsigned long part = duration / groupCount;
      if (part < 100) part = 100; // ensure a tiny minimum visible time

      // Display each group sequentially
      for (int g = 0; g < groupCount; g++) {
        int idx = g * 2;
        String l1 = (idx < chunkCount) ? chunks[idx] : "";
        String l2 = (idx + 1 < chunkCount) ? chunks[idx + 1] : "";
        showTwoLines(l1, l2);

        // Wait part ms (but keep absolute timing roughly synced)
        unsigned long displayUntil = millis() + part;
        while ((long)millis() < (long)displayUntil) {
          // busy-wait
        }
      }
      // leftover milliseconds (duration % groupCount) are implicitly handled by the timing
    }
  }

  // End of lyrics — stop here
  while (1) {
    // do nothing
  }
}
