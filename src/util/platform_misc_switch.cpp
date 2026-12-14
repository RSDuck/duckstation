#include "platform_misc.h"

#include "common/log.h"

#include <switch.h>

Log_SetChannel(PlatformMisc);

namespace PlatformMisc {

// we can technically suspend the screen saver on Switch
// but I think it works perfectly fine for games
void SuspendScreensaver()
{}

void ResumeScreensaver()
{}

bool PlaySoundAsync(const char* path)
{
    // I probably need to come up with something awful to mix it in with audren
    return false;
}

std::optional<std::string> ShowSoftwareKeyboard(const char* guide_text, const char* initial_text, bool password)
{
    // swkbd only shows the header/sub text for short strings, so the guide text is the only hint we can rely on.
    static constexpr u32 MAX_LENGTH = 500;

    SwkbdConfig kbd;
    Result rc = swkbdCreate(&kbd, 0);
    if (R_FAILED(rc))
    {
        Log_ErrorFmt("swkbdCreate() failed: 0x{:X}", rc);
        return std::nullopt;
    }

    if (password)
        swkbdConfigMakePresetPassword(&kbd);
    else
        swkbdConfigMakePresetDefault(&kbd);

    swkbdConfigSetStringLenMax(&kbd, MAX_LENGTH);
    if (guide_text)
        swkbdConfigSetGuideText(&kbd, guide_text);
    if (initial_text && !password)
        swkbdConfigSetInitialText(&kbd, initial_text);

    std::string text(MAX_LENGTH * 4 + 1, '\0'); // UTF-8 output, up to 4 bytes per character
    rc = swkbdShow(&kbd, text.data(), text.size());
    swkbdClose(&kbd);
    if (R_FAILED(rc))
    {
        // Also returned when the user presses cancel.
        Log_InfoFmt("Software keyboard closed without input (0x{:X})", rc);
        return std::nullopt;
    }

    text.resize(std::char_traits<char>::length(text.c_str()));
    Log_InfoFmt("Software keyboard returned {} characters", text.size());
    return text;
}

} // namespace PlatformMisc
