
/** $VER: foo_sid.cpp (2026.12.06) **/

#include <pch.h>

#include <sdk/foobar2000.h>
#include <sdk/coreDarkMode.h>

#include <atlbase.h>
#include <atlapp.h>

#include <atlcrack.h>
#include <atlctrls.h>
#include <atlmisc.h>

#include <foobar2000/helpers/atl-misc.h>
#include <foobar2000/helpers/dropdown_helper.h>

#include <builders/residfp-builder/residfp.h>
#include <builders/sidlite-builder/sidlite.h>

#include <sidplayfp/SidConfig.h>
#include <sidplayfp/SidInfo.h>
#include <sidplayfp/SidTuneInfo.h>
#include <sidplayfp/sidplayfp.h>

#include <utils/SidDatabase.h>
#include <utils/STILview/stil.h>

#include "Resource.h"

#include "SidTuneMod.h"
#include "ROMs.hpp"

#pragma region GUIDs

// Quality

static const GUID CfgCoreGUIDOld            = { 0xc9e01956, 0x6eab, 0x46e3, { 0xae, 0xa1, 0x2a, 0x8a, 0x3a, 0x34, 0x38, 0x2d } };
static const GUID CfgCoreGUID               = { 0x2d465c6e, 0xcf78, 0x4f80, { 0x8d, 0x30, 0x46, 0x22, 0x12, 0xe4, 0x27, 0x2f } };
static const GUID CfgSampleRateGUID         = { 0x9033ceab, 0x97e6, 0x451f, { 0xb3, 0xdd, 0xf7, 0xa8, 0x75, 0x65, 0x7e, 0x67 } };
static const GUID CfgStereoSeparationGUID   = { 0x0278879d, 0x7c46, 0x41a4, { 0x9f, 0x42, 0x27, 0x86, 0xd3, 0x2b, 0x5b, 0xbe } };

// Length

static const GUID CfgLoopForeverGUID        = { 0x7aba4483, 0x9480, 0x4f9b, { 0xad, 0xb5, 0xba, 0x2a, 0x49, 0x5e, 0xab, 0x22 } };
static const GUID CfgDefaultLengthInMSGUID  = { 0x6228be43, 0xcbb1, 0x48e4, { 0x94, 0x88, 0x0f, 0x42, 0x42, 0x09, 0x1b, 0xb7 } };
static const GUID CfgFadeLengthGUID         = { 0x4143484b, 0x5a86, 0x40f6, { 0xbd, 0x86, 0x5d, 0x7b, 0x0a, 0x33, 0xd5, 0xbd } };
static const GUID CfgDatabasePathGUID       = { 0xdf4f3ee1, 0xe765, 0x4bcb, { 0x87, 0x57, 0x4b, 0x3a, 0x27, 0xbb, 0x0c, 0x8c } };
static const GUID CfgHistoryRateGUID        = { 0x6ecf3074, 0xfa4d, 0x4717, { 0xb0, 0xb1, 0xc3, 0x11, 0xc3, 0xae, 0xba, 0x80 } };

// Overrides

static const GUID CfgClockOverrideGUID      = { 0xd0fc838c, 0x9433, 0x409a, { 0x93, 0xe4, 0x0b, 0x89, 0xd3, 0xb4, 0xfb, 0x15 } };
static const GUID CfgModelOverrideGUID      = { 0x9df20a98, 0xdfa4, 0x461c, { 0x8f, 0x67, 0x60, 0x09, 0xfd, 0x93, 0x45, 0x90 } };

// ReSIDfp

static const GUID CfgFilter6581CurveGUID    = { 0x8dca8173, 0xc912, 0x4c79, { 0xbb, 0xcf, 0x1a, 0xc0, 0x05, 0xdc, 0xe6, 0xd3 } };
static const GUID CfgFilter6581RangeGUID    = { 0xb77131d0, 0x4cab, 0x434a, { 0xb5, 0x02, 0xb4, 0x15, 0xc2, 0x64, 0xe2, 0xd1 } };

static const GUID CfgFilter8580CurveGUIDOld = { 0x58ed05bf, 0xa672, 0x43d1, { 0xa8, 0x7d, 0xbd, 0x4d, 0x8b, 0xfc, 0xe7, 0xb3 } };
static const GUID CfgFilter8580CurveGUID    = { 0x69abcef1, 0xf460, 0x45a4, { 0x85, 0x83, 0xdf, 0xf0, 0x50, 0x1a, 0xda, 0xc7 } };

static const GUID CfgCWSGUID                = { 0x0e5df7c6, 0x6aa9, 0x41ba, { 0x95, 0xbe, 0xc2, 0x17, 0x1b, 0xc8, 0xf5, 0xab } };
static const GUID CfgOld6581CapsGUID        = { 0x70510afd, 0x7df0, 0x4bc8, { 0x82, 0xee, 0xe1, 0xf9, 0x56, 0xe8, 0x6a, 0x61 } };

static const GUID CfgDACLeakageGUID         = { 0x20dcf3ac, 0x2d16, 0x4142, { 0x94, 0xd9, 0xa8, 0xec, 0xc0, 0xdf, 0xcf, 0x88 } };
static const GUID CfgWaveOffsetGUID         = { 0x05935782, 0x0371, 0x49e6, { 0xba, 0x27, 0x8b, 0x91, 0xa5, 0xd3, 0xd0, 0xc8 } };
static const GUID CfgDCBResGUID             = { 0x23d2eb9d, 0x2dbe, 0x49d9, { 0x9c, 0xb5, 0x19, 0x5e, 0x21, 0x74, 0x34, 0xd2 } };

#pragma endregion

enum
{
    CoreReSIDfp = 0,
    CoreSIDLite = 1,
};

enum
{
    CfgSampleRateDefault = 44100,
    CfgCoreDefault = CoreReSIDfp,
    CfgStereoSeparationDefault = 50,

    CfgLoopForeverDefault = 0,
    CfgDefaultLengthInMSDefault = 180'000,
    CfgFadeLengthDefault = 200,

    CfgClockOverrideDefault = 0,
    CfgModelOverrideDefault = 0,

    CfgFilter6581CurveDefault = 128,
    CfgFilter6581RangeDefault = 128,

    CfgFilter8580CurveDefault = 128,

    CfgCWSDefault = 0, // Average
    CfgOld6581CapsDefault = false,

    CfgDACLeakageDefault = 256,
    CfgWaveOffsetDefault = 256,
    CfgDCBResDefault = 0,
};

static cfg_int CfgSampleRate        (CfgSampleRateGUID,         CfgSampleRateDefault);
static cfg_int CfgCoreOld           (CfgCoreGUIDOld,            -1);
static cfg_int CfgCore              (CfgCoreGUID,               CfgCoreDefault);
static cfg_int CfgStereoSeparation  (CfgStereoSeparationGUID,   CfgStereoSeparationDefault);

static cfg_int CfgLoopForever       (CfgLoopForeverGUID,        CfgLoopForeverDefault);
static cfg_int CfgDefaultLengthInMS (CfgDefaultLengthInMSGUID,  CfgDefaultLengthInMSDefault);
static cfg_int CfgFadeLength        (CfgFadeLengthGUID,         CfgFadeLengthDefault);

static cfg_int CfgClockOverride     (CfgClockOverrideGUID,      CfgClockOverrideDefault);
static cfg_int CfgModelOverride     (CfgModelOverrideGUID,      CfgModelOverrideDefault);

static cfg_int CfgFilter6581Curve   (CfgFilter6581CurveGUID,    CfgFilter6581CurveDefault);
static cfg_int CfgFilter6581Range   (CfgFilter6581RangeGUID,    CfgFilter6581RangeDefault);

static cfg_int CfgFilter8580CurveOld(CfgFilter8580CurveGUIDOld, -1);
static cfg_int CfgFilter8580Curve   (CfgFilter8580CurveGUID,    CfgFilter8580CurveDefault);

static cfg_int CfgCWS               (CfgCWSGUID,                CfgCWSDefault);
static cfg_bool CfgOld6581Caps      (CfgOld6581CapsGUID,        CfgOld6581CapsDefault);
static cfg_int CfgDACLeakage        (CfgDACLeakageGUID,         CfgDACLeakageDefault);
static cfg_int CfgWaveOffset        (CfgWaveOffsetGUID,         CfgWaveOffsetDefault);
static cfg_int CfgDCBRes            (CfgDCBResGUID,             CfgDCBResDefault);

#pragma region InitQuit

class InitQuitHandler : public initquit
{
public:
    InitQuitHandler() = default;

    InitQuitHandler(const InitQuitHandler &) = delete;
    InitQuitHandler(const InitQuitHandler &&) = delete;

    InitQuitHandler& operator=(const InitQuitHandler &) = delete;
    InitQuitHandler& operator=(InitQuitHandler &&) = delete;

    virtual ~InitQuitHandler() = default;

    void on_init() override
    {
        // Migrate old settings.
        if (CfgFilter8580CurveOld > 0)
        {
            if (CfgFilter8580CurveOld <= 12500)
            {
                CfgFilter8580Curve = (CfgFilter8580CurveOld - 150) * 128 / (12500 - 150);
            }
            else
            if (CfgFilter8580CurveOld <= 22050)
            {
                CfgFilter8580Curve = 128 + ((CfgFilter8580CurveOld - 12500) / (22050 - 12500));
            }
            else
            {
                CfgFilter8580Curve = 128;
            }

            CfgFilter8580CurveOld = -1;
        }

        if (CfgCoreOld > 0)
        {
            CfgCore = CfgCoreDefault;

            CfgCoreOld = -1;
        }
    }

    void on_quit() noexcept override
    {
    }
};

#pragma endregion

#pragma region HVSC

/// <summary>
/// Replaces parts of the database path with pseudo variables.
/// </summary>
static void SanitizeDatabasePathName(const char * src, bool fromConfig, pfc::string_base & dst) noexcept
{
    dst.reset();

    if (src == nullptr || (src && *src == '\0'))
        return;

    pfc::string ModulePathName;

    ::uGetModuleFileName(NULL, ModulePathName);

    ModulePathName.truncate(ModulePathName.scan_filename() - 1);

    pfc::string ComponentPathName = core_api::get_my_full_path();

    ComponentPathName.truncate(ComponentPathName.scan_filename() - 1);

    pfc::string ProfilePathName;

    foobar2000_io::extract_native_path(core_api::get_profile_path(), ProfilePathName);

    if (fromConfig)
    {
        while (*src)
        {
            t_size Index = pfc::string_find_first(src, '<');

            dst.add_string(src, Index);

            if (Index != pfc::infinite_size)
            {
                if (!pfc::strcmp_partial(src + Index, "<player path>"))
                    dst += ModulePathName;
                else
                if (!pfc::strcmp_partial(src + Index, "<profile path>"))
                    dst += ProfilePathName;
                else
                if (!pfc::strcmp_partial(src + Index, "<component path>"))
                    dst += ComponentPathName;

                Index = pfc::string_find_first(src, '>', Index);

                if (Index != pfc::infinite_size)
                    ++Index;
            }

            if (Index == pfc::infinite_size)
                Index = ::strlen(src);

            src += Index;
        }
    }
    else
    {
        while (*src)
        {
            const size_t ModulePathNameIndex = pfc::string_find_first(src, ModulePathName);

            t_size Index = ModulePathNameIndex;

            const size_t ComponentPathNameIndex = pfc::string_find_first(src, ComponentPathName);

            if (ComponentPathNameIndex < Index)
                Index = ComponentPathNameIndex;

            const size_t ProfilePathNameIndex = pfc::string_find_first(src, ProfilePathName);

            if (ProfilePathNameIndex < Index)
                Index = ProfilePathNameIndex;

            dst.add_string(src, Index);

            if (Index != pfc::infinite_size)
            {
                if (Index == ComponentPathNameIndex)
                {
                    dst += "<component path>";
                    src += Index + ComponentPathName.length();
                }
                else
                if (Index == ProfilePathNameIndex)
                {
                    dst += "<profile path>";
                    src += Index + ProfilePathName.length();
                }
                else
                if (Index == ModulePathNameIndex)
                {
                    dst += "<player path>";
                    src += Index + ModulePathName.length();
                }
            }

            if (Index == pfc::infinite_size)
                Index = ::strlen(src);

            src += Index;
        }
    }
}

static cfg_string _CfgDatabaseFilePath(CfgDatabasePathGUID, "");
static SidDatabase _HVSC;
static critical_section _HVSCLock;
static bool _IsHVSCLoaded = false;

/// <summary>
/// Loads the HSVC database.
/// </summary>
static void LoadHVSC() noexcept
{
    pfc::string FilePath;

    ::SanitizeDatabasePathName(_CfgDatabaseFilePath.get_value(), true, FilePath);

    if (FilePath.length() == 0)
        return;

    auto FilePathW = pfc::stringcvt::string_wide_from_utf8(FilePath);

    const DWORD Attributes = ::GetFileAttributesW(FilePathW);

    if (Attributes == INVALID_FILE_ATTRIBUTES)
    {
        console::print("Database file \"", FilePath, "\" not found.");

        return;
    }

    _IsHVSCLoaded = _HVSC.open(FilePathW);

    if (!_IsHVSCLoaded)
        console::print("Failed to load HSVC database: ", _HVSC.error());
}

/// <summary>
/// Unloads the database.
/// </summary>
static void UnloadHVSC() noexcept
{
    _HVSC.close();

    _IsHVSCLoaded = false;
}

#pragma endregion

#pragma region STIL

static STIL _STIL;
static pfc::string _STILRoot;
static critical_section _STILLock;
static bool _IsSTILLoaded = false;

/// <summary>
/// Loads the STIL database.
/// </summary>
static void LoadSTIL() noexcept
{
    pfc::string FilePath;

    ::SanitizeDatabasePathName(_CfgDatabaseFilePath.get_value(), true, FilePath);

    if (FilePath.length() == 0)
        return;

    // get from path\hvsc\DOCUMENTS\Songlengths.md5 to path\hvsc
    size_t pos = FilePath.lastIndexOf('\\');

    if (pos != std::string::npos && pos > 0)
    {
        pos = FilePath.lastIndexOf('\\', pos - 1);

        if (pos != std::string::npos)
            FilePath = FilePath.subString(0, pos);
    }

    if (FilePath.length() == 0)
        return;

    _STILRoot = FilePath;
    _IsSTILLoaded = _STIL.setBaseDir(_STILRoot.c_str());
}

static std::vector<std::string> StilSplitString(const char * s, std::string regexp) noexcept
{
    std::vector<std::string> list;
    std::string str(s);

    std::regex r(regexp);
    std::sregex_iterator rt(str.begin(), str.end(), r), rend;
    std::string final(s);

    for (; rt != rend; ++rt)
    {
        std::string token(rt->prefix());
        list.push_back(token);
        final = rt->suffix();
    }

    list.push_back(final);

    return list;
}

static std::vector<std::string> StilGetMatchGroups(const char * s, std::string regexp) noexcept
{
    std::vector<std::string> list;
    std::string str(s);

    std::regex re(regexp, std::regex_constants::icase);
    std::sregex_iterator next(str.begin(), str.end(), re);
    std::sregex_iterator end;

    while (next != end)
    {
        std::smatch match = *next;

        for (size_t group = 1; group < match.size(); group++)
        {
            // Process the group stored in match[group]
            list.push_back(match[group]);
        }
        next++;
    }
    return list;
}

static std::string StilTrimEntry(const char * stilValuePtr) noexcept
{
    pfc::string stilValueStr;

    if (stilValuePtr && stilValuePtr[0])
    {

        stilValueStr = stilValuePtr;

        // skip '  TITLE: ' etc.
        if (stilValueStr.length() > 9)
            stilValueStr = stilValueStr.subString(9);

        // erase final '\n'
        if (stilValueStr.endsWith('\n'))
            stilValueStr.truncate_last_char();

        // erase any new lines and leading spaces
        stilValueStr.replace_string("\n         ", " ");
    }

    return stilValueStr.c_str();
}

static std::string StilGetAbsEntry(const char * absPath, uint32_t subSongIndex, STIL::STILField field) noexcept
{
    return StilTrimEntry(_STIL.getAbsEntry(absPath, (int) subSongIndex, field));
}

static std::string StilGetAbsGlobalComment(const char* absPath) noexcept
{
    return StilTrimEntry(_STIL.getAbsGlobalComment(absPath));
}

static void UnloadStil() noexcept
{
    _IsHVSCLoaded = false;
}

#pragma endregion

#pragma region Input

static const char * _NoExtensions[] = { nullptr };
static const char * _Extensions[] = { ".str", nullptr };

static critical_section _ReSIDfpLock;

class InputHandler : public input_stubs
{
public:
    InputHandler() noexcept = default;

    InputHandler(const InputHandler&) = delete;
    InputHandler(const InputHandler&&) = delete;

    InputHandler & operator=(const InputHandler&) = delete;
    InputHandler & operator=(InputHandler&&) = delete;

    virtual ~InputHandler() = default;

    #pragma region input_impl

    /// <summary>
    /// Opens the specified file and parses it.
    /// </summary>
    void open(service_ptr_t<file> file, const char * filePath, t_input_open_reason reason, abort_callback & abortHandler)
    {
        if (reason == input_open_info_write)
            throw exception_tagging_unsupported();

        if (file.is_empty())
            filesystem::g_open(file, filePath, filesystem::open_mode_read, abortHandler);

        _FileStats = file->get_stats(abortHandler);

        _FileStats2 = file->get_stats2_((uint32_t) stats2_all, abortHandler);

        if ((_FileStats2.m_size == 0) || (_FileStats2.m_size > (t_filesize)1 << 30))
            throw exception_io_unsupported_format();

        const char ** Extensions = (pfc::stricmp_ascii(pfc::string_extension(filePath), "mus") == 0) ? _Extensions : _NoExtensions;

        _Tune = std::make_unique<sid_tune_t>(file, std::string(filePath), Extensions);

        if (_Tune->getStatus() == 0)
            throw exception_io_unsupported_format(_Tune->statusString());

        _SampleRate       = (uint32_t) CfgSampleRate;
        _StereoSeparation = (int) CfgStereoSeparation;
    }

    static bool g_is_our_content_type(const char *) noexcept
    {
        return false;
    }

    static bool g_is_our_path(const char *, const char * extension) noexcept
    {
        return !::_stricmp(extension, "sid") || !::_stricmp(extension, "psid") || !::_stricmp(extension, "rsid") || !::_stricmp(extension, "mus");
    }

    static GUID g_get_guid() noexcept
    {
        return { 0x7fff51a2, 0x5130, 0x4307, { 0x95, 0x22, 0x16, 0xf9, 0x74, 0xd, 0x61, 0xde } };
    }

    static const char * g_get_name() noexcept
    {
        return STR_COMPONENT_NAME;
    }

    static GUID g_get_preferences_guid() noexcept
    {
        return { 0x206017ac, 0x421, 0x4d37, { 0x9b, 0x1f, 0x99, 0xb9, 0xea, 0xde, 0x74, 0x4e } };
    }

    #pragma endregion

    #pragma region input_info_reader

    unsigned get_subsong_count()
    {
        return _Tune->getInfo()->songs();
    }

    t_uint32 get_subsong(unsigned int subSongIndex) noexcept
    {
        return subSongIndex;
    }

    /// <summary>
    /// Retrieves information about specified subsong.
    /// </summary>
    void get_info(t_uint32 subSongIndex, file_info & fileInfo, abort_callback &)
    {
        const SidTuneInfo * TuneInfo = _Tune->getInfo();

        if (TuneInfo == nullptr)
            return;

        {
            auto Length = (uint32_t) CfgDefaultLengthInMS;

            {
                insync(_HVSCLock);

                if (!_IsHVSCLoaded)
                    ::LoadHVSC();
            }

            if (_IsHVSCLoaded)
            {
                char md5[SidTune::MD5_LENGTH + 1];

                _Tune->createMD5New(md5);

                const int LengthFromDatabase = _HVSC.lengthMs(md5, subSongIndex + 1);

                if (LengthFromDatabase > 0)
                    Length = (uint32_t) LengthFromDatabase;
            }

            fileInfo.set_length(double(Length) / 1'000.0);
        }

        // General info
        fileInfo.info_set_int("channels", 2);
        fileInfo.info_set("encoding", "synthesized");

        // Specific info
        {
            fileInfo.info_set_int("sid_chip_count", TuneInfo->sidChips());

            const clock_t ClockSpeed = TuneInfo->clockSpeed();

            if (ClockSpeed == SidTuneInfo::CLOCK_NTSC || ClockSpeed == SidTuneInfo::CLOCK_PAL)
                fileInfo.info_set("clock_speed", ClockSpeed == SidTuneInfo::CLOCK_NTSC ? "NTSC" : "PAL");

            fileInfo.info_set("sid_model", TuneInfo->sidModel(0) == SidTuneInfo::SIDMODEL_8580 ? "8580" : "6581");
        }

        // Metadata info
        {
            const uint32_t InfoCount = TuneInfo->numberOfInfoStrings();

            //if ((InfoCount >= 1) && TuneInfo->infoString(0) && TuneInfo->infoString(0)[0])
            //    fileInfo.meta_add(TuneInfo->songs() > 1 ? "album" : "title", pfc::stringcvt::string_utf8_from_ansi(TuneInfo->infoString(0)));

            //if ((InfoCount >= 2) && TuneInfo->infoString(1) && TuneInfo->infoString(1)[0])
            //    fileInfo.meta_add("artist", pfc::stringcvt::string_utf8_from_ansi(TuneInfo->infoString(1)));

            //if ((InfoCount >= 3) && TuneInfo->infoString(2) && TuneInfo->infoString(2)[0])
            //    fileInfo.meta_add("copyright", pfc::stringcvt::string_utf8_from_ansi(TuneInfo->infoString(2)));

            // STIL data
            {
                const uint32_t subSongNo = subSongIndex + 1;

                // Get values from TuneInfo
                std::string SIDTrackNo;
                std::string SIDTitle;
                std::string SIDArtist;
                std::string SIDCopyright;
                std::string SIDDate;

                if (TuneInfo->songs() > 1)
                    SIDTrackNo += std::to_string(subSongNo);

                if (InfoCount >= 1 && TuneInfo->infoString(0) && TuneInfo->infoString(0)[0])
                    SIDTitle = TuneInfo->infoString(0);

                if (InfoCount >= 2 && TuneInfo->infoString(1) && TuneInfo->infoString(1)[0])
                    SIDArtist = TuneInfo->infoString(1);

                if (InfoCount >= 3 && TuneInfo->infoString(2) && TuneInfo->infoString(2)[0])
                    SIDCopyright = TuneInfo->infoString(2);

                std::string TempSIDDate = std::string(TuneInfo->infoString(2), 0, 4);

                if ((TempSIDDate.length() == 4) && (::strtol(TempSIDDate.c_str(), nullptr, 10) > 0))
                    SIDDate = TempSIDDate;

                // Get values from STIL
                std::string STILName;
                std::string STILTitle;
                std::string STILArtist;
                std::string STILGenre;
                std::string STILSongComment;
                std::string STILFileComment;
                std::string STILGlobalComment;

                {
                    insync(_STILLock);

                    if (!_IsSTILLoaded)
                        ::LoadSTIL();
                }

                if (_IsSTILLoaded)
                {
                    pfc::string NativePath;

                    if (foobar2000_io::extract_native_path(TuneInfo->path(), NativePath))
                    {
                        std::string FilePath = NativePath.c_str();

                        // Warning: FilePath is case-sensitive. E.g. use "/MUSICIANS" instead of "/Musicians"
                        STILName          = StilGetAbsEntry(FilePath.c_str(), subSongNo, STIL::name);
                        STILTitle         = StilGetAbsEntry(FilePath.c_str(), subSongNo, STIL::title);
                        STILArtist        = StilGetAbsEntry(FilePath.c_str(), subSongNo, STIL::artist);
                        STILSongComment   = StilGetAbsEntry(FilePath.c_str(), subSongNo, STIL::comment);
                        STILFileComment   = StilGetAbsEntry(FilePath.c_str(), 0,         STIL::comment);
                        STILGlobalComment = StilGetAbsGlobalComment(FilePath.c_str());

                        // Try to determine the genre from the file path.
                        {
                            const auto ToUpper = [](std::string value) -> std::string
                            {
                                std::transform(value.begin(), value.end(), value.begin(), [](unsigned char ch) { return (char) std::toupper(ch); });

                                return value;
                            };

                            std::string Genre = FilePath.c_str();
                            std::string Root = _STILRoot.c_str();

                            // Remove trailing separators from Root.
                            while (!Root.empty() && (Root.back() == '\\' || Root.back() == '/'))
                                Root.pop_back();

                            // Compare the root case-insensitively.
                            if (Genre.length() > Root.length() && ToUpper(Genre.substr(0, Root.length())) == ToUpper(Root) && (Genre[Root.length()] == '\\' || Genre[Root.length()] == '/'))
                            {
                                const size_t GenreStart = Root.length() + 1;
                                const size_t GenreEnd = Genre.find_first_of("\\/", GenreStart);

                                if (GenreEnd != std::string::npos && (GenreEnd > GenreStart))
                                {
                                    Genre = ToUpper(Genre.substr(GenreStart, GenreEnd - GenreStart));

                                    if (Genre == "DEMOS")
                                        STILGenre = "Demos";
                                    else
                                    if (Genre == "GAMES")
                                        STILGenre = "Games";
                                    else
                                    if (Genre == "MUSICIANS")
                                        STILGenre = "Musicians";
                                    else
                                        STILGenre = Genre;

                                    STILGenre = "C64 HVSC " + STILGenre;
                                }
                            }
                        }
                    }
                }

                std::string Title(SIDTitle);

                if (!STILName.empty())
                    Title = STILName;
                else
                if (TuneInfo->songs() > 1)
                    Title += " (song " + SIDTrackNo + ")";

                if (!SIDTrackNo.empty())
                    fileInfo.meta_add("tracknumber", pfc::stringcvt::string_utf8_from_ansi(SIDTrackNo.c_str()));

                if (!Title.empty())
                    fileInfo.meta_add("title", pfc::stringcvt::string_utf8_from_ansi(Title.c_str()));

                if (!SIDTitle.empty())
                    fileInfo.meta_add("album", pfc::stringcvt::string_utf8_from_ansi(SIDTitle.c_str()));

                if (!SIDCopyright.empty())
                    fileInfo.meta_add("copyright", pfc::stringcvt::string_utf8_from_ansi(SIDCopyright.c_str()));

                if (!SIDDate.empty())
                    fileInfo.meta_add("date", pfc::stringcvt::string_utf8_from_ansi(SIDDate.c_str()));

                if (!STILGenre.empty())
                    fileInfo.meta_add("genre", pfc::stringcvt::string_utf8_from_ansi(STILGenre.c_str()));

                // Split artists in multiple artists tags
                if (!SIDArtist.empty())
                {
                    std::vector<std::string> Artists = StilSplitString(SIDArtist.c_str(), "( *& *)|( *, *)");

                    // Add all listed artists
                    for (std::vector<std::string>::iterator Artist = Artists.begin(); Artist != Artists.end(); ++Artist)
                    {
                        std::string s((*Artist).c_str());

                        fileInfo.meta_add("artist", pfc::stringcvt::string_utf8_from_ansi(s.c_str()));
                    }

                    // Add album artist
                    std::vector<std::string> Aliases = StilGetMatchGroups(Artists[0].c_str(), "(.*?) *(?:<\\?>|\\(.*?\\))");

                    std::string AlbumArtist(Artists[0]);

                    if (!Aliases.empty())
                        AlbumArtist = Aliases[0];

                    fileInfo.meta_add("album artist", pfc::stringcvt::string_utf8_from_ansi(AlbumArtist.c_str()));
                }

                // NB: foobar Selection properties only show 1000 chars in main window
                if (!STILSongComment.empty())
                    fileInfo.meta_add("stil_song_comment", pfc::stringcvt::string_utf8_from_ansi(STILSongComment.c_str()));

                if (!STILFileComment.empty())
                    fileInfo.meta_add("stil_file_comment", pfc::stringcvt::string_utf8_from_ansi(STILFileComment.c_str()));

                if (!STILGlobalComment.empty())
                    fileInfo.meta_add("stil_global_comment", pfc::stringcvt::string_utf8_from_ansi(STILGlobalComment.c_str()));

                if (!STILArtist.empty())
                    fileInfo.meta_add("stil_original_artist", pfc::stringcvt::string_utf8_from_ansi(STILArtist.c_str()));

                if (!STILTitle.empty())
                    fileInfo.meta_add("stil_original_title", pfc::stringcvt::string_utf8_from_ansi(STILTitle.c_str()));
            }

            for (uint32_t i = 3; i < InfoCount; ++i)
            {
                const char * Info = TuneInfo->infoString(i);

                if ((Info != nullptr) && (Info[0] != '\0'))
                    fileInfo.meta_add("info", pfc::stringcvt::string_utf8_from_ansi(Info));
            }

            const uint32_t CommentCount = TuneInfo->numberOfCommentStrings();

            for (uint32_t i = 0; i < CommentCount; ++i)
            {
                const char * Comment = TuneInfo->commentString(i);

                if ((Comment != nullptr) && (Comment[0] != '\0') && (::strcmp(Comment, "--- SAVED WITH SIDPLAY ---") != 0))
                    fileInfo.meta_add("comment", pfc::stringcvt::string_utf8_from_ansi(Comment));
            }
        }
    }

    /// <summary>
    /// Provides means for communication of context specific data with the decoder. The decoder should do nothing and return 0 if it does not recognize the passed arguments.
    /// </summary>
    size_t extended_param(const GUID & type, size_t arg1, void *, size_t)
    {
        if (type == input_params::set_preferred_sample_rate)
        {
            _SampleRate = (uint32_t) arg1;

            return 1;
        }

        if (type == input_params::seeking_expensive)
            return 1;

        return 0;
    }

    #pragma endregion

    #pragma region input_info_reader_v2

    t_filestats2 get_stats2(uint32_t, abort_callback &) const noexcept
    {
        return _FileStats2;
    }

    t_filestats get_file_stats(abort_callback &) const noexcept
    {
        return _FileStats;
    }

    #pragma endregion

    #pragma region input_info_writer

    void retag_set_info(t_uint32, const file_info &, abort_callback &)
    {
        throw exception_tagging_unsupported();
    }

    void retag_commit(abort_callback&)
    {
        throw exception_tagging_unsupported();
    }

    void remove_tags(abort_callback&)
    {
        throw exception_tagging_unsupported();
    }

    #pragma endregion

    #pragma region input_decoder

    /// <summary>
    /// Initializes the decoder before playing the specified subsong. Resets playback position to the beginning of specified subsong.
    /// </summary>
    void decode_initialize(t_uint32 subSongIndex, unsigned flags, abort_callback &)
    {
        _Tune->selectSong(subSongIndex + 1);

//      const int RequiredChipCount = _Tune->getInfo()->sidChips();

        auto LengthInMS = (uint32_t) CfgDefaultLengthInMS;

        {
            {
                insync(_HVSCLock);

                if (!_IsHVSCLoaded)
                    ::LoadHVSC();
            }

            if (_IsHVSCLoaded)
            {
                const int LengthFromDatabase = _HVSC.lengthMs(*_Tune);

                if (LengthFromDatabase > 0)
                    LengthInMS = (uint32_t) LengthFromDatabase;
            }
        }

        {
            _Engine = std::make_unique<sidplayfp>();

            _Engine->setRoms(kernel, basic, chargen);

            if (!_Engine->load(_Tune.get()))
                throw exception_io_data(_Engine->error());
        }

        {
            _Builder = nullptr;

            switch (CfgCore)
            {
                case CoreReSIDfp:
                {
                    insync(_ReSIDfpLock);

                    std::unique_ptr<ReSIDfpBuilder> NewBuilder(new ReSIDfpBuilder("ReSIDfp"));

                    if (NewBuilder)
                    {
                        // Old MOS6581
                        NewBuilder->filter6581Curve((double) CfgFilter6581Curve / 256.);
                        NewBuilder->filter6581Range((double) CfgFilter6581Range / 256.);

                        // New CSG8580
                        NewBuilder->filter8580Curve((double) CfgFilter8580Curve / 256.);

                        NewBuilder->combinedWaveformsStrength((SidConfig::sid_cw_t) (int) CfgCWS);
                        NewBuilder->enableOld6581caps(CfgOld6581Caps);

                        // Since libresidfp 3.1
                        NewBuilder->dacLeakage((double) CfgDACLeakage / 256.);   // Between 0 (no leakage) and 1 (standard leakage) (default 1.0)
                        NewBuilder->offset6581((double) CfgWaveOffset / 256.);   // Between 0 (average digis) and 1 (loud digis) (default 1.0)
                        NewBuilder->dcbRes((double) CfgDCBRes / 256.);           // Between 0 (10KOhm => ~1.6Hz) and 1 (1KOhm => ~16Hz) (default 0.0)

                        _Builder = std::move(NewBuilder);
                    }
                    break;
                }

                case CoreSIDLite:
                {
                    std::unique_ptr<SIDLiteBuilder> NewBuilder(new SIDLiteBuilder("SIDLite"));

                    if (NewBuilder)
                        _Builder = std::move(NewBuilder);
                    break;
                }

                default:
                    throw exception_io_unsupported_feature("Unknown core");
            }
        }

        {
            auto Config = _Engine->config();

            // Intended C64 model when unknown or forced.
            if (CfgClockOverride)
            {
                Config.forceC64Model = true;
                Config.defaultC64Model = (CfgClockOverride == 1) ? SidConfig::PAL : SidConfig::NTSC;
            }

            // Intended SID model when unknown or forced.
            if (CfgModelOverride)
            {
                Config.forceSidModel = true;
                Config.defaultSidModel = (CfgModelOverride == 1) ? SidConfig::MOS6581 : SidConfig::MOS8580;
            }

//          Config.digiBoost;                                           // Enable digiboost when 8580 SID model is used
//          Config.ciaModel;                                            // Intended CIA model
            Config.frequency            = (uint_least32_t)_SampleRate;  // Sampling frequency
//          Config.secondSidAddress;                                    // Extra SID chip address
//          Config.thirdSidAddress;                                     // Extra SID chip address
            Config.sidEmulation         = _Builder.get();               // Selected emulation: reSIDfp, reSID, hardSID or exSID.
//          Config.powerOnDelay;                                        // In cycles
            Config.samplingMethod       = SidConfig::INTERPOLATE;       // Sampling method

            if (!_Engine->config(Config))
                throw exception_io_data(_Engine->error());
        }

        {
            const auto & Info = _Engine->info();

            console::print(STR_COMPONENT_BASENAME " is using ", Info.name(), " ", Info.version(), " (Kernal: ", Info.kernalDesc(), ", BASIC: ", Info.basicDesc(), ", CharGen: ", Info.chargenDesc(), ").");
        }

        _Engine->initMixer(true);

        if (!CfgLoopForever || (flags & input_flag_no_looping))
        {
            _Length     = (uint32_t)((__int64) LengthInMS    * _SampleRate / 1'000) * 2;
            _FadeLength = (uint32_t)(          CfgFadeLength * _SampleRate / 1'000) * 2;
        }
        else
        {
            _Length     = 0;
            _FadeLength = 0;
        }

        _Position         = 0;
        _IsEOF            = false;
        _IsDynamicInfoSet = false;
    }

    /// <summary>
    /// Reads/decodes one chunk of audio data.
    /// </summary>
    bool decode_run(audio_chunk & audioChunk, abort_callback & abortHandler)
    {
        abortHandler.check();

        if (_IsEOF || ((_Length != 0) && (_Position >= _Length)))
            return false;

        // Render the frames.
        const int FrameCount = _Engine->play(20'000);

        if (FrameCount < 0)
        {
            if (_Engine->error())
                throw exception_io_data(_Engine->error());

            _IsEOF = true;
        }

        // Mix the samples.
        if (_SrcFrames.size() < (size_t) FrameCount * 2)
            _SrcFrames.resize((size_t) FrameCount * 2);

        const uint32_t SampleCount = _Engine->mix(_SrcFrames.data(), (uint32_t) FrameCount);

        // Set the audio chunk parameters.
        audioChunk.grow_data_size(SampleCount);
        audioChunk.set_srate(_SampleRate);
        audioChunk.set_channels(2);

        audio_sample * DstFrames = audioChunk.get_data();

        if (DstFrames == nullptr)
            return false;

        // Convert the samples from 16-bit signed integer to audio_sample format.
        audio_math::convert_from_int16(_SrcFrames.data(), SampleCount, DstFrames, (audio_sample) 1.0);

        // Convert to mid/side. Scale side difference according to user setting.
        {
            const audio_sample ScaleFactor = (audio_sample) _StereoSeparation * (audio_sample) 0.005; // percent, pre-scaled by half

            audio_sample * p = DstFrames;

            for (uint32_t i = 0; i < SampleCount; i += 2)
            {
                const audio_sample Mid  = (p[0] + p[1]) * (audio_sample) 0.5;
                const audio_sample Side = (p[0] - p[1]) * ScaleFactor;

                *p++ = Mid + Side;
                *p++ = Mid - Side;
            }
        }

        // Fade the samples when getting near the end of the song.
        {
            const uint32_t Head = _Position;
            const uint32_t Tail = SampleCount;

            if ((_Length != 0) && (Tail + _FadeLength > _Length))
            {
                const audio_sample ScaleFactor = (audio_sample) 1.0 / (audio_sample) _FadeLength;

                audio_sample * p = DstFrames;

                for (uint32_t i = Head; i < Tail; i += 2)
                {
                    if (i <= _Length)
                    {
                        const audio_sample FadeFactor = (audio_sample)(_Length - i) * ScaleFactor;

                        *p++ *= FadeFactor;
                        *p++ *= FadeFactor;
                    }
                    else
                    {
                        *p++ = (audio_sample) 0.0;
                        *p++ = (audio_sample) 0.0;
                    }
                }
            }
        }

        audioChunk.set_sample_count(SampleCount / 2); // In frames

        _Position += SampleCount;

        return true;
    }

    /// <summary>
    /// Seeks to the specified time offset.
    /// </summary>
    void decode_seek(double positionInSeconds, abort_callback & abortHandler)
    {
        const auto NewPosition = (uint32_t) audio_math::time_to_samples(positionInSeconds, _SampleRate) * 2;

        if (NewPosition < _Position)
        {
            _Engine->reset();

            _Position = 0;
        }

        _IsEOF = false;

        while (_Position < NewPosition)
        {
            abortHandler.check();

            // Render the frames.
            const int FrameCount = _Engine->play(20'000);

            if (FrameCount < 0)
            {
                if (_Engine->error())
                    throw exception_io_data(_Engine->error());

                _IsEOF = true;
                break;
            }

            // Mix the samples.
            if (_SrcFrames.size() < (size_t) FrameCount * 2)
                _SrcFrames.resize((size_t) FrameCount * 2);

            const uint32_t SampleCount = _Engine->mix(_SrcFrames.data(), (uint32_t) FrameCount);

            _Position += SampleCount;
        }
    }

    /// <summary>
    /// Returns true if the input decoder supports seeking.
    /// </summary>
    bool decode_can_seek() noexcept
    {
        return true;
    }

    /// <summary>
    /// Returns dynamic VBR bitrate etc...
    /// </summary>
    bool decode_get_dynamic_info(file_info & fileInfo, double & timestampDelta)
    {
        if (_IsDynamicInfoSet)
            return false;

        fileInfo.info_set_int("samplerate", _SampleRate);

        timestampDelta = 0.;
        _IsDynamicInfoSet = true;

        return true;
    }

    #pragma endregion

private:
    uint32_t _SampleRate    = 0;
    int _StereoSeparation   = 0;

    uint32_t _Length        = 0; // In samples
    uint32_t _Position      = 0; // In samples
    uint32_t _FadeLength    = 0; // In samples

    bool _IsEOF             = false;
    bool _IsDynamicInfoSet  = false;

    std::unique_ptr<sid_tune_t> _Tune;
    std::unique_ptr<sidplayfp> _Engine;
    std::unique_ptr<sidbuilder> _Builder;

    std::vector<int16_t> _SrcFrames;

    t_filestats _FileStats;
    t_filestats2 _FileStats2;
};

#pragma endregion

#pragma region Preferences

const char * parseTime(const char * str, int_least32_t & result); // From "SidDatabase.cpp"

static cfg_dropdown_history CfgSampleRateHistory(CfgHistoryRateGUID, 16);

static const uint32_t _SampleRates[] = { 8'000, 11'025, 16'000, 22'050, 24'000, 32'000, 44'100, 48'000, 64'000, 88'200, 96'000 };

class preferences_t : public CDialogImpl<preferences_t>, public preferences_page_instance
{
public:
    preferences_t(preferences_page_callback::ptr callback) : _PageCallback(callback) { }

    preferences_t(const preferences_t &) = delete;
    preferences_t(const preferences_t &&) = delete;

    preferences_t & operator=(const preferences_t &) = delete;
    preferences_t & operator=(preferences_t &&) = delete;

    virtual ~preferences_t() noexcept = default;

    // Note that we don't bother doing anything regarding destruction of our class.
    // The host ensures that our dialog is destroyed first, then the last reference to our preferences_page_instance object is released, causing our object to be deleted.

    // Dialog resource ID
    enum
    {
        IDD = IDD_CONFIG
    };

    t_uint32 get_state() override;
    void apply() override;
    void reset() override;

    BEGIN_MSG_MAP(preferences_t)
        MSG_WM_INITDIALOG(OnInitDialog)

        MSG_WM_CTLCOLORDLG(OnCtlColorDlg)

        COMMAND_HANDLER_EX(IDC_SAMPLERATE, CBN_EDITCHANGE, OnEditChange)
        COMMAND_HANDLER_EX(IDC_SAMPLERATE, CBN_SELCHANGE, OnSelectionChange)

        COMMAND_HANDLER_EX(IDC_SID_OVERRIDE, CBN_SELCHANGE, OnSelectionChange)

        COMMAND_HANDLER_EX(IDC_LOOP_FOREVER, BN_CLICKED, OnButtonClick)

        COMMAND_HANDLER_EX(IDC_FADE, EN_CHANGE, OnEditChange)

        COMMAND_HANDLER_EX(IDC_DB_PATH_SET, BN_CLICKED, OnSetDatabasePath)
        COMMAND_HANDLER_EX(IDC_DB_PATH_CLEAR, BN_CLICKED, OnClearDatabasePath)
        COMMAND_HANDLER_EX(IDC_DLENGTH, EN_CHANGE, OnEditChange)

        COMMAND_HANDLER_EX(IDC_SID_BUILDER, CBN_SELCHANGE, OnSelectionChange)
        COMMAND_HANDLER_EX(IDC_CLOCK_OVERRIDE, CBN_SELCHANGE, OnSelectionChange)

        COMMAND_HANDLER_EX(IDC_CWS, CBN_SELCHANGE, OnSelectionChange)

        COMMAND_HANDLER_EX(IDC_OLD_CAPS, BN_CLICKED, OnButtonClick)

        MSG_WM_HSCROLL(OnHScroll);

        DROPDOWN_HISTORY_HANDLER(IDC_SAMPLERATE, CfgSampleRateHistory)
    END_MSG_MAP()

private:
    BOOL OnInitDialog(CWindow, LPARAM) noexcept;

    CTrackBarCtrl InitSlider(int sliderId, int textId, int32_t value) const noexcept;
    void ResetSlider(CTrackBarCtrl & slider, int textId, int32_t value) noexcept;

    HBRUSH OnCtlColorDlg(HDC, HWND) const noexcept;

    void OnEditChange(UINT, int, CWindow) noexcept;
    void OnSelectionChange(UINT, int, CWindow) noexcept;
    void OnButtonClick(UINT, int, CWindow) noexcept;

    void OnSetDatabasePath(UINT, int, CWindow) noexcept;
    void OnClearDatabasePath(UINT, int, CWindow) noexcept;
    void OnHScroll(int, short, CScrollBar scrollBar) noexcept;
    bool HasChanged() noexcept;
    void OnChanged() noexcept;

    void UpdateDatabaseStatusText() const noexcept;

private:
    const preferences_page_callback::ptr _PageCallback;

    fb2k::CCoreDarkModeHooks _DarkModeHooks;

    CTrackBarCtrl _SliderStereoSeparation;
    CTrackBarCtrl _Slider6581;
    CTrackBarCtrl _Slider8580;

    CTrackBarCtrl _SliderDACLeakage;
    CTrackBarCtrl _SliderWaveOffset;
    CTrackBarCtrl _SliderDCBRes;
};

/// <summary>
/// 
/// </summary>
t_uint32 preferences_t::get_state()
{
    t_uint32 state = preferences_state::resettable | preferences_state::dark_mode_supported;

    if (HasChanged())
        state |= preferences_state::changed;

    return state;
}

/// <summary>
/// 
/// </summary>
void preferences_t::reset()
{
    SendDlgItemMessage(IDC_LOOP_FOREVER, BM_SETCHECK, CfgLoopForeverDefault);

    SendDlgItemMessage(IDC_SID_BUILDER, CB_SETCURSEL, CfgCoreDefault);
    SendDlgItemMessage(IDC_CLOCK_OVERRIDE, CB_SETCURSEL, CfgClockOverrideDefault);
    SendDlgItemMessage(IDC_SID_OVERRIDE, CB_SETCURSEL, CfgModelOverrideDefault);

    ::uSetDlgItemText(m_hWnd, IDC_DLENGTH, pfc::format_time_ex((double) CfgDefaultLengthInMSDefault / 1'000.0));
    ::uSetDlgItemText(m_hWnd, IDC_DB_PATH, "");

    SetDlgItemInt(IDC_SAMPLERATE, CfgSampleRateDefault, FALSE);
    SetDlgItemInt(IDC_FADE, CfgFadeLengthDefault, FALSE);

    {
        _SliderStereoSeparation.SetPos(CfgStereoSeparationDefault);

        pfc::string Text = pfc::format_int(CfgStereoSeparationDefault).c_str();

        Text += "%";

        ::uSetDlgItemText(m_hWnd, IDC_TEXT_SSEP, Text);
    }

    ResetSlider(_Slider6581, IDC_TEXT_6581, CfgFilter6581CurveDefault);
    ResetSlider(_Slider8580, IDC_TEXT_8580, CfgFilter8580CurveDefault);

    ResetSlider(_SliderDACLeakage, IDC_DAC_LEAKAGE_TEXT, CfgDACLeakageDefault);
    ResetSlider(_SliderWaveOffset, IDC_WAVE_OFFSET_TEXT, CfgWaveOffsetDefault);
    ResetSlider(_SliderDCBRes,     IDC_DCB_RES_TEXT,     CfgDCBResDefault);

    SendDlgItemMessage(IDC_CWS, CB_SETCURSEL, (WPARAM) CfgCWSDefault);

    SendDlgItemMessage(IDC_OLD_CAPS, BM_SETCHECK, CfgOld6581CapsDefault);

    OnChanged();
}

/// <summary>
/// 
/// </summary>
void preferences_t::apply()
{
    {
        const UINT SampleRate = std::clamp(GetDlgItemInt(IDC_SAMPLERATE, NULL, FALSE), 6'000u, 192'000u);

        SetDlgItemInt(IDC_SAMPLERATE, SampleRate, FALSE);

        char temp[16];

        ::_itoa_s((int) SampleRate, temp, _countof(temp), 10);

        CfgSampleRateHistory.add_item(temp);

        CfgSampleRate = (t_int32) SampleRate;
    }

    {
        pfc::string Text;

        ::uGetDlgItemText(m_hWnd, IDC_DB_PATH, Text);

        pfc::string DatabaseFilePath;

        ::SanitizeDatabasePathName(Text, false, DatabaseFilePath);

        _CfgDatabaseFilePath = DatabaseFilePath;

        {
            insync(_HVSCLock);

            ::UnloadHVSC();
            ::LoadHVSC();
        }

        {
            insync(_STILLock);

            ::UnloadStil();
            ::LoadSTIL();
        }

        UpdateDatabaseStatusText();
    }

    {
        pfc::string LengthString;

        ::uGetDlgItemText(m_hWnd, IDC_DLENGTH, LengthString);

        int_least32_t Timestamp = 0;

        try
        {
            const char * bar = LengthString.get_ptr();

            ::parseTime(bar, Timestamp);
        }
        catch (...)
        {
        }

        if (Timestamp)
            CfgDefaultLengthInMS = Timestamp;
        else
            ::uSetDlgItemText(m_hWnd, IDC_DLENGTH, pfc::format_time_ex((double) CfgDefaultLengthInMS / 1'000.0));
    }

    CfgStereoSeparation = _SliderStereoSeparation.GetPos();

    CfgCore             = (t_int32) SendDlgItemMessage(IDC_SID_BUILDER, CB_GETCURSEL);

    CfgFadeLength       = (t_int32) GetDlgItemInt(IDC_FADE, NULL, FALSE);
    CfgLoopForever      = (t_int32) SendDlgItemMessage(IDC_LOOP_FOREVER, BM_GETCHECK);

    CfgClockOverride    = (t_int32) SendDlgItemMessage(IDC_CLOCK_OVERRIDE, CB_GETCURSEL);
    CfgModelOverride    = (t_int32) SendDlgItemMessage(IDC_SID_OVERRIDE, CB_GETCURSEL);

    CfgFilter6581Curve  = _Slider6581.GetPos();
    CfgFilter8580Curve  = _Slider8580.GetPos();

    CfgCWS              = (t_int32) SendDlgItemMessage(IDC_CWS, CB_GETCURSEL);

    CfgOld6581Caps      = (bool) SendDlgItemMessage(IDC_OLD_CAPS, BM_GETCHECK);

    CfgDACLeakage       = _SliderDACLeakage.GetPos();
    CfgWaveOffset       = _SliderWaveOffset.GetPos();
    CfgDCBRes           = _SliderDCBRes.GetPos();

    OnChanged();
}

/// <summary>
/// 
/// </summary>
BOOL preferences_t::OnInitDialog(CWindow, LPARAM) noexcept
{
    SendDlgItemMessage(IDC_LOOP_FOREVER, BM_SETCHECK, (WPARAM) CfgLoopForever);

    ::uSetDlgItemText(m_hWnd, IDC_DLENGTH, pfc::format_time_ex((double) CfgDefaultLengthInMS / 1'000.0));
    ::uSetDlgItemText(m_hWnd, IDC_DB_PATH, _CfgDatabaseFilePath.get_value());

    UpdateDatabaseStatusText();

    {
        CWindow w;

        {
            char Temp[16] = { };

            SetDlgItemInt(IDC_FADE, (UINT) CfgFadeLength, FALSE);

            ::uSendMessage(GetDlgItem(IDC_FADE), EM_LIMITTEXT, 3, 0);

            for (int n = _countof(_SampleRates); n--;)
            {
                if (_SampleRates[n] != (uint32_t) CfgSampleRate)
                {
                    _itoa_s((int) _SampleRates[n], Temp, _countof(Temp), 10);
                    CfgSampleRateHistory.add_item(Temp);
                }
            }

            _itoa_s((int) CfgSampleRate, Temp, _countof(Temp), 10);

            CfgSampleRateHistory.add_item(Temp);

            w = GetDlgItem(IDC_SAMPLERATE);

            CfgSampleRateHistory.setup_dropdown(w);

            ::SendMessage(w, CB_SETCURSEL, 0, 0);
        }

        w = GetDlgItem(IDC_SID_BUILDER);

        ::uSendMessageText(w, CB_ADDSTRING, 0, "ReSIDfp");
        ::uSendMessageText(w, CB_ADDSTRING, 0, "SIDLite");

        ::SendMessage(w, CB_SETCURSEL, (WPARAM) CfgCore, 0);

        // Clock speed
        w = GetDlgItem(IDC_CLOCK_OVERRIDE);

        ::uSendMessageText(w, CB_ADDSTRING, 0, "As input file specifies");
        ::uSendMessageText(w, CB_ADDSTRING, 0, "Force PAL");
        ::uSendMessageText(w, CB_ADDSTRING, 0, "Force NTSC");

        ::SendMessage(w, CB_SETCURSEL, (WPARAM) CfgClockOverride, 0);

        // Clock model
        w = GetDlgItem(IDC_SID_OVERRIDE);

        ::uSendMessageText(w, CB_ADDSTRING, 0, "As input file specifies");
        ::uSendMessageText(w, CB_ADDSTRING, 0, "Force 6581");
        ::uSendMessageText(w, CB_ADDSTRING, 0, "Force 8580");

        ::SendMessage(w, CB_SETCURSEL, (WPARAM) CfgModelOverride, 0);
    }

    pfc::string Value;

    // Stereo Separation
    {
        _SliderStereoSeparation = GetDlgItem(IDC_SLIDER_SSEP);

        _SliderStereoSeparation.SetRangeMin(0);
        _SliderStereoSeparation.SetRangeMax(150);
        _SliderStereoSeparation.SetPos((int) CfgStereoSeparation);

        Value = pfc::format_int(CfgStereoSeparation);
        Value += "%";

        ::uSetDlgItemText(m_hWnd, IDC_TEXT_SSEP, Value);
    }

    // Old SID (MOS 6581) filter curve
    _Slider6581 = InitSlider(IDC_SLIDER_6581, IDC_TEXT_6581, (int32_t) CfgFilter6581Curve);

    // New SID (CSG 8580/MOS 6582) filter curve
    _Slider8580 = InitSlider(IDC_SLIDER_8580, IDC_TEXT_8580, (int32_t) CfgFilter8580Curve);

    // Combined waveforms strength
    {
        auto w = (CComboBox) GetDlgItem(IDC_CWS);

        w.AddString(L"Average");
        w.AddString(L"Weak");
        w.AddString(L"Strong");

        w.SetCurSel(0);
    }

    // Old 6581 Caps
    SendDlgItemMessage(IDC_OLD_CAPS, BM_SETCHECK, (WPARAM) CfgOld6581Caps);

    // Wave offset
    _SliderWaveOffset = InitSlider(IDC_WAVE_OFFSET, IDC_WAVE_OFFSET_TEXT, (int32_t) CfgWaveOffset);

    // DAC Leakage
    _SliderDACLeakage = InitSlider(IDC_DAC_LEAKAGE, IDC_DAC_LEAKAGE_TEXT, (int32_t) CfgDACLeakage);

    // DC-Blocker Resolution
    _SliderDCBRes = InitSlider(IDC_DCB_RES, IDC_DCB_RES_TEXT, (int32_t) CfgDCBRes);

    _DarkModeHooks.AddDialogWithControls(*this);

    return FALSE;
}

/// <summary>
/// 
/// </summary>
CTrackBarCtrl preferences_t::InitSlider(int sliderId, int textId, int32_t value) const noexcept
{
    auto Slider = (CTrackBarCtrl) GetDlgItem(sliderId);

    Slider.SetRangeMin(0);
    Slider.SetRangeMax(256);
    Slider.SetPos(value);

    pfc::string Value = pfc::format_float(value / 256., 0, 2);

    ::uSetDlgItemText(m_hWnd, (UINT) textId, Value);

    Slider.EnableWindow((CfgCore == CoreReSIDfp) ? TRUE : FALSE);

    return Slider;
}

/// <summary>
/// 
/// </summary>
void preferences_t::ResetSlider(CTrackBarCtrl & slider, int textId, int32_t value) noexcept
{
    slider.SetPos(value);

    pfc::string Text = pfc::format_float((double) value / 256., 0, 2);

    ::uSetDlgItemText(m_hWnd, (UINT) textId, Text);
}

/// <summary>
/// Returns a brush that the system uses to draw the dialog background. For layout debugging purposes.
/// </summary>
HBRUSH preferences_t::OnCtlColorDlg(HDC, HWND) const noexcept
{
#ifdef _DEBUG
    return ::CreateSolidBrush(0xE8E8E8);
#else
    return FALSE;
#endif
}

/// <summary>
/// 
/// </summary>
void preferences_t::OnEditChange(UINT, int, CWindow) noexcept
{
    OnChanged();
}

/// <summary>
/// 
/// </summary>
void preferences_t::OnSelectionChange(UINT, int, CWindow wnd) noexcept
{
    if (wnd == GetDlgItem(IDC_SID_BUILDER))
    {
        const BOOL Enable = (wnd.SendMessage(CB_GETCURSEL) == CoreReSIDfp);

        _Slider6581.EnableWindow(Enable);
        _Slider8580.EnableWindow(Enable);

        ::EnableWindow(GetDlgItem(IDC_CWS), Enable);
        ::EnableWindow(GetDlgItem(IDC_OLD_CAPS), Enable);

        _SliderDACLeakage.EnableWindow(Enable);
        _SliderWaveOffset.EnableWindow(Enable);
        _SliderDCBRes.EnableWindow(Enable);
    }

    OnChanged();
}

/// <summary>
/// 
/// </summary>
void preferences_t::OnButtonClick(UINT, int, CWindow) noexcept
{
    OnChanged();
}

/// <summary>
/// 
/// </summary>
void preferences_t::OnHScroll(int, short, CScrollBar scrollBar) noexcept
{
    pfc::string Value;

    if (scrollBar.m_hWnd == _SliderStereoSeparation.m_hWnd)
    {
        Value = pfc::format_int(_SliderStereoSeparation.GetPos());
        Value += "%";

        ::uSetDlgItemText(m_hWnd, IDC_TEXT_SSEP, Value);
    }
    else
    if (scrollBar.m_hWnd == _Slider6581.m_hWnd)
    {
        Value = pfc::format_float(_Slider6581.GetPos() / 256., 0, 2);

        ::uSetDlgItemText(m_hWnd, IDC_TEXT_6581, Value);
    }
    else
    if (scrollBar.m_hWnd == _Slider8580.m_hWnd)
    {
        Value = pfc::format_float(_Slider8580.GetPos() / 256., 0, 2);

        ::uSetDlgItemText(m_hWnd, IDC_TEXT_8580, Value);
    }
    else
    if (scrollBar.m_hWnd == _SliderWaveOffset.m_hWnd)
    {
        Value = pfc::format_float(_SliderWaveOffset.GetPos() / 256., 0, 2);

        ::uSetDlgItemText(m_hWnd, IDC_WAVE_OFFSET_TEXT, Value);
    }
    else
    if (scrollBar.m_hWnd == _SliderDACLeakage.m_hWnd)
    {
        Value = pfc::format_float(_SliderDACLeakage.GetPos() / 256., 0, 2);

        ::uSetDlgItemText(m_hWnd, IDC_DAC_LEAKAGE_TEXT, Value);
    }
    else
    if (scrollBar.m_hWnd == _SliderDCBRes.m_hWnd)
    {
        Value = pfc::format_float(_SliderDCBRes.GetPos() / 256., 0, 2);

        ::uSetDlgItemText(m_hWnd, IDC_DCB_RES_TEXT, Value);
    }

    OnChanged();
}

/// <summary>
/// 
/// </summary>
void preferences_t::OnSetDatabasePath(UINT, int, CWindow) noexcept
{
    pfc::string Text;

    ::uGetDlgItemText(m_hWnd, IDC_DB_PATH, Text);

    pfc::string DatabaseFilePath;

    ::SanitizeDatabasePathName(Text, true, DatabaseFilePath);

    pfc::string DatabaseDirectoryPathName(DatabaseFilePath);

    DatabaseDirectoryPathName.truncate(DatabaseDirectoryPathName.scan_filename());

    if (::uGetOpenFileName(core_api::get_main_window(), "Song length database|Songlengths.md5", 1, 0, "Choose SidPlay Song-Lengths Database...", DatabaseDirectoryPathName, DatabaseFilePath, false))
    {
        ::SanitizeDatabasePathName(DatabaseFilePath, false, Text);

        ::uSetDlgItemText(m_hWnd, IDC_DB_PATH, Text);

        OnChanged();
    }
}

/// <summary>
/// 
/// </summary>
void preferences_t::OnClearDatabasePath(UINT, int, CWindow) noexcept
{
    ::uSetDlgItemText(m_hWnd, IDC_DB_PATH, "");

    OnChanged();
}

/// <summary>
/// 
/// </summary>
bool preferences_t::HasChanged() noexcept
{
    if (GetDlgItemInt(IDC_SAMPLERATE, NULL, FALSE) != (UINT) CfgSampleRate)
        return true;

    if (GetDlgItemInt(IDC_FADE, NULL, FALSE) != (UINT) CfgFadeLength)
        return true;

    if (SendDlgItemMessage(IDC_LOOP_FOREVER, BM_GETCHECK) != CfgLoopForever)
        return true;

    if (SendDlgItemMessage(IDC_CLOCK_OVERRIDE, CB_GETCURSEL) != CfgClockOverride)
        return true;

    if (SendDlgItemMessage(IDC_SID_OVERRIDE, CB_GETCURSEL) != CfgModelOverride)
        return true;

    if (SendDlgItemMessage(IDC_SID_BUILDER, CB_GETCURSEL) != CfgCore)
        return true;

    if (_SliderStereoSeparation.GetPos() != CfgStereoSeparation)
        return true;

    if (_Slider6581.GetPos() != CfgFilter6581Curve)
        return true;

    if (_Slider8580.GetPos() != CfgFilter8580Curve)
        return true;

    if (SendDlgItemMessage(IDC_CWS, CB_GETCURSEL) != CfgCWS)
        return true;

    if (SendDlgItemMessage(IDC_OLD_CAPS, BM_GETCHECK) != CfgOld6581Caps)
        return true;

    if (_SliderDACLeakage.GetPos() != CfgDACLeakage)
        return true;

    if (_SliderWaveOffset.GetPos() != CfgWaveOffset)
        return true;

    if (_SliderDCBRes.GetPos() != CfgDCBRes)
        return true;

    {
        pfc::string Text;

        ::uGetDlgItemText(m_hWnd, IDC_DB_PATH, Text);

        pfc::string DatabaseFilePath;

        ::SanitizeDatabasePathName(Text, false, DatabaseFilePath);

        if (::stricmp_utf8(DatabaseFilePath, _CfgDatabaseFilePath.get_value()) != 0)
            return true;
    }

    {
        pfc::string Text;

        ::uGetDlgItemText(m_hWnd, IDC_DLENGTH, Text);

        int_least32_t Timestamp = 0;

        try
        {
            std::ignore = ::parseTime(Text.get_ptr(), Timestamp);
        }
        catch (...)
        {
        }

        if ((Timestamp != 0) && Timestamp != CfgDefaultLengthInMS)
            return true;
    }

    return false;
}

/// <summary>
/// 
/// </summary>
void preferences_t::OnChanged() noexcept
{
    //tell the host that our state has changed to enable/disable the apply button appropriately.
    _PageCallback->on_state_changed();
}

/// <summary>
/// 
/// </summary>
void preferences_t::UpdateDatabaseStatusText() const noexcept
{
    insync(_HVSCLock);

    ::uSetDlgItemText(m_hWnd, IDC_DB_STATUS, _IsHVSCLoaded ? "Loaded": "Not loaded");
}

#pragma endregion

#pragma region Preferences Page

class PreferencePage : public preferences_page_impl<preferences_t>
{
public:
    PreferencePage() noexcept = default;

    PreferencePage(const PreferencePage &) = delete;
    PreferencePage(const PreferencePage &&) = delete;

    PreferencePage & operator=(const PreferencePage &) = delete;
    PreferencePage & operator=(PreferencePage &&) = delete;

    virtual ~PreferencePage() noexcept = default;

    const char * get_name() noexcept override
    {
        return InputHandler::g_get_name();
    }

    GUID get_guid() noexcept override
    {
        return InputHandler::g_get_preferences_guid();
    }

    GUID get_parent_guid() noexcept override
    {
        return guid_input;
    }
};

#pragma endregion

DECLARE_FILE_TYPE("SID files", "*.SID;*.PSID;*.RSID;*.MUS");

static initquit_factory_t<InitQuitHandler> _InitQuitFactory;
static input_factory_t<InputHandler> _InputFactory;
static preferences_page_factory_t<PreferencePage> _PreferencePageFactory;

#include "Patrons.h"

namespace
{
    #pragma warning(disable: 4265 5026 5027 26433 26436 26455)
    DECLARE_COMPONENT_VERSION
    (
        STR_COMPONENT_NAME,
        STR_COMPONENT_VERSION,
        STR_COMPONENT_BASENAME " " STR_COMPONENT_VERSION "\n"
            STR_COMPONENT_COPYRIGHT "\n"
            STR_COMPONENT_COMMENTS "\n"
            "\n"
            STR_COMPONENT_DESCRIPTION "\n"
            "\n"
            "Built with foobar2000 SDK " TOSTRING(FOOBAR2000_SDK_VERSION) "\n"
            "on " __DATE__ " " __TIME__ ".\n"
            "\n"
            "Based on residfp.\n"
            "\n"
            "Licensed under the GNU GPL, see COPYING.txt.\n"
            "\n"
            "kode54's patrons: https://www.patreon.com/kode54\n"
            "\n"
            KODE54_PATRONS
    );

    VALIDATE_COMPONENT_FILENAME(STR_COMPONENT_FILENAME);
}
