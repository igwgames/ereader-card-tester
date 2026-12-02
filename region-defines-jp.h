#define CHAR_A 'A'
#define CHAR_0 '0'

// Defines kept in a singular file to allow treating JP and EN different.
// This version shortens some text to fit the double-width font the JP e+ uses.
// It also avoids symbols, as I did not include that clause in my shift-jis
// conversion.

#define TEXT_REGION_ERROR "Region Error"
#define TEXT_SCAN_SUCCESS "Scan success"
#define TEXT_FORMAT_NES "  nes"
#define TEXT_FORMAT_BIN "  bin"
#define TEXT_CHECKSUM "Checksum 0x"
#define TEXT_EQPREV " EQL"
#define TEXT_NEPREV " NEQ"
#define TEXT_TITLE "Scan Tester"
#define TEXT_COMPANY "2026 IGW Games"
#define TEXT_SCAN_A_CARD "Scan a Card"
#define TEXT_INFO_BELOW "Info appears below!"
#define TEXT_A_BUTTON "A Scans Card"
#define TEXT_LR_BUTTON "LR toggle music"
#define TEXT_SCAN_A_CARD_DASHED TEXT_SCAN_A_CARD
#define TEXT_READ_ERROR " READ ERROR "
#define TEXT_TIMED_OUT " TIMED OUT "