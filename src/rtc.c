#include "global.h"
#include "battle_pike.h"
#include "battle_pyramid.h"
#include "datetime.h"
#include "rtc.h"
#include "string_util.h"
#include "strings.h"
#include "text.h"
#include "fake_rtc.h"
#include "overworld.h"

// iwram bss
static u16 sErrorStatus;
static struct SiiRtcInfo sRtc;
static struct SiiRtcInfo sRtcreal;
static u8 sProbeResult;
static u16 sSavedIme;

// iwram common
COMMON_DATA struct Time gLocalTime = {0};

static void RealRTC_CalcTimeDifference(struct Time *result, struct SiiRtcInfo *t1, struct Time *t2);

// const rom
static const u8 sText_AM[] = _("AM");
static const u8 sText_PM[] = _("PM");

static const struct SiiRtcInfo sRtcDummy = {0, MONTH_JAN, 1}; // 2000 Jan 1

const s32 sNumDaysInMonths[MONTH_COUNT] =
{
    [MONTH_JAN - 1] = 31,
    [MONTH_FEB - 1] = 28,
    [MONTH_MAR - 1] = 31,
    [MONTH_APR - 1] = 30,
    [MONTH_MAY - 1] = 31,
    [MONTH_JUN - 1] = 30,
    [MONTH_JUL - 1] = 31,
    [MONTH_AUG - 1] = 31,
    [MONTH_SEP - 1] = 30,
    [MONTH_OCT - 1] = 31,
    [MONTH_NOV - 1] = 30,
    [MONTH_DEC - 1] = 31,
};

void RtcDisableInterrupts(void)
{
    sSavedIme = REG_IME;
    REG_IME = 0;
}

void RtcRestoreInterrupts(void)
{
    REG_IME = sSavedIme;
}

u32 ConvertBcdToBinary(u8 bcd)
{
    //if (OW_USE_FAKE_RTC)
        //return bcd;// very confused as to why this has to return the same value its sent. hm.

    if (bcd > 0x9F)
        return 0xFF;

    if ((bcd & 0xF) <= 9)
    {
        return ((10 * ((bcd >> 4) & 0xF)) + (bcd & 0xF));
    }
    return 0xFF;
}

bool8 IsLeapYear(u32 year)
{
    if ((year % 4 == 0 && year % 100 != 0) || (year % 400 == 0))
        return TRUE;

    return FALSE;
}

u16 ConvertDateToDayCount(u8 year, u8 month, u8 day)
{
    s32 i;
    u16 dayCount = 0;

    for (i = year - 1; i >= 0; i--)
    {
        dayCount += 365;

        if (IsLeapYear(i) == TRUE)
            dayCount++;
    }

    for (i = 0; i < month - 1; i++)
        dayCount += sNumDaysInMonths[i];

    if (month > MONTH_FEB && IsLeapYear(year) == TRUE)
        dayCount++;

    dayCount += day;

    return dayCount;
}

u16 RtcGetDayCount(struct SiiRtcInfo *rtc)
{
    u8 year, month, day;

    year = (rtc->year);//ConvertBcdToBinary
    month = (rtc->month);//ConvertBcdToBinary
    day = (rtc->day);//ConvertBcdToBinary
    return ConvertDateToDayCount(year, month, day);
}


u16 RtcGetDayCountReal(struct SiiRtcInfo *rtc)/// unused..
{
    //u8 year, month, day;

   // year = ConvertBcdToBinary(rtc->year);//ConvertBcdToBinary
   // month = ConvertBcdToBinary(rtc->month);//ConvertBcdToBinary
   // day = ConvertBcdToBinary(rtc->day);//ConvertBcdToBinary
    return 0xFF; //ConvertDateToDayCount(year, month, day);
}

void RtcInit(void)
{
    //if (OW_USE_FAKE_RTC)
    //    return;

    sErrorStatus = 0;

    RtcDisableInterrupts();
    SiiRtcUnprotect();
    sProbeResult = SiiRtcProbe();
    RtcRestoreInterrupts();

    if ((sProbeResult & 0xF) != 1)
    {
        sErrorStatus = RTC_INIT_ERROR;
        return;
    }

    if (sProbeResult & 0xF0)
        sErrorStatus = RTC_INIT_WARNING;
    else
        sErrorStatus = 0;
    //assertf(FALSE, "errorflags %d", sErrorStatus);

    RtcGetRawInfo(&sRtcreal);//must be raw info else the error statuses will never update. why is this sometimes giving me a dead screen. nightmare
    sErrorStatus |= RealRtcCheckInfo(&sRtcreal);
}

u16 RtcGetErrorStatus(void)
{
    return sErrorStatus;
}

void RtcGetInfo(struct SiiRtcInfo *rtc)
{
    if (OW_USE_FAKE_RTC)
        FakeRtc_GetRawInfo(rtc);
    else if (sErrorStatus & RTC_ERR_FLAG_MASK)
        *rtc = sRtcDummy;
    else
        RtcGetRawInfo(rtc);
}

void RtcGetInfoReal(struct SiiRtcInfo *rtc)
{
    if (sErrorStatus & RTC_ERR_FLAG_MASK)
        *rtc = sRtcDummy;
    else
        RtcGetRawInfo(rtc);
}

void RtcGetDateTime(struct SiiRtcInfo *rtc)
{
    RtcDisableInterrupts();
    SiiRtcGetDateTime(rtc);
    RtcRestoreInterrupts();
}

void RtcGetStatus(struct SiiRtcInfo *rtc)
{
    RtcDisableInterrupts();
    SiiRtcGetStatus(rtc);
    RtcRestoreInterrupts();
}

void RtcGetRawInfo(struct SiiRtcInfo *rtc)
{
    RtcGetStatus(rtc);
    RtcGetDateTime(rtc);
}

u16 RealRtcCheckInfo(struct SiiRtcInfo *rtc)
{
    u16 errorFlags = 0;
    s32 year;
    s32 month;
    s32 value;

    //if (OW_USE_FAKE_RTC)
       // return 0;

    if (rtc->status & SIIRTCINFO_POWER)
        errorFlags |= RTC_ERR_POWER_FAILURE;

    if (!(rtc->status & SIIRTCINFO_24HOUR))
        errorFlags |= RTC_ERR_12HOUR_CLOCK;

    year = ConvertBcdToBinary(rtc->year);

    if (year == 0xFF)
        errorFlags |= RTC_ERR_INVALID_YEAR;

    month = ConvertBcdToBinary(rtc->month);

    if (month == 0xFF || month == 0 || month > MONTH_COUNT)
    {
        errorFlags |= (RTC_ERR_INVALID_MONTH | RTC_ERR_INVALID_DAY);
    }
    else // this should never check the date when month is fucked, as sNumDaysInMonths is reliant on a month and must be checked.
    {
        value = ConvertBcdToBinary(rtc->day);

        if (value == 0xFF)
            errorFlags |= RTC_ERR_INVALID_DAY;

        if (month == MONTH_FEB)
        {
            if (value > IsLeapYear(year) + sNumDaysInMonths[month - 1])
                errorFlags |= RTC_ERR_INVALID_DAY;
        }
        else
        {
            if (value > sNumDaysInMonths[month - 1])
                errorFlags |= RTC_ERR_INVALID_DAY;
        }
    }
    value = ConvertBcdToBinary(rtc->hour);

    if (value > HOURS_PER_DAY)
        errorFlags |= RTC_ERR_INVALID_HOUR;

    value = ConvertBcdToBinary(rtc->minute);

    if (value > MINUTES_PER_HOUR)
        errorFlags |= RTC_ERR_INVALID_MINUTE;

    value = ConvertBcdToBinary(rtc->second);

    if (value > SECONDS_PER_MINUTE)
        errorFlags |= RTC_ERR_INVALID_SECOND;

    return errorFlags;
}

void RtcReset(void)
{
    if (OW_USE_FAKE_RTC)
    {
        FakeRtc_Reset();
        //return;
    }

    RtcDisableInterrupts();
    SiiRtcReset();
    RtcRestoreInterrupts();
}

static void UNUSED FormatDecimalTime(u8 *dest, s32 hour, s32 minute, s32 second)
{
    dest = ConvertIntToDecimalStringN(dest, hour, STR_CONV_MODE_LEADING_ZEROS, 2);
    *dest++ = CHAR_COLON;
    dest = ConvertIntToDecimalStringN(dest, minute, STR_CONV_MODE_LEADING_ZEROS, 2);
    *dest++ = CHAR_COLON;
    dest = ConvertIntToDecimalStringN(dest, second, STR_CONV_MODE_LEADING_ZEROS, 2);
    *dest = EOS;
}

static void UNUSED FormatHexTime(u8 *dest, s32 hour, s32 minute, s32 second)
{
    dest = ConvertIntToHexStringN(dest, hour, STR_CONV_MODE_LEADING_ZEROS, 2);
    *dest++ = CHAR_COLON;
    dest = ConvertIntToHexStringN(dest, minute, STR_CONV_MODE_LEADING_ZEROS, 2);
    *dest++ = CHAR_COLON;
    dest = ConvertIntToHexStringN(dest, second, STR_CONV_MODE_LEADING_ZEROS, 2);
    *dest = EOS;
}

static void UNUSED FormatHexRtcTime(u8 *dest)
{
    FormatHexTime(dest, sRtc.hour, sRtc.minute, sRtc.second);
}

static void UNUSED FormatDecimalDate(u8 *dest, s32 year, s32 month, s32 day)
{
    dest = ConvertIntToDecimalStringN(dest, year, STR_CONV_MODE_LEADING_ZEROS, 4);
    *dest++ = CHAR_HYPHEN;
    dest = ConvertIntToDecimalStringN(dest, month, STR_CONV_MODE_LEADING_ZEROS, 2);
    *dest++ = CHAR_HYPHEN;
    dest = ConvertIntToDecimalStringN(dest, day, STR_CONV_MODE_LEADING_ZEROS, 2);
    *dest = EOS;
}

static void UNUSED FormatHexDate(u8 *dest, s32 year, s32 month, s32 day)
{
    dest = ConvertIntToHexStringN(dest, year, STR_CONV_MODE_LEADING_ZEROS, 4);
    *dest++ = CHAR_HYPHEN;
    dest = ConvertIntToHexStringN(dest, month, STR_CONV_MODE_LEADING_ZEROS, 2);
    *dest++ = CHAR_HYPHEN;
    dest = ConvertIntToHexStringN(dest, day, STR_CONV_MODE_LEADING_ZEROS, 2);
    *dest = EOS;
}

void RtcCalcTimeDifference(struct SiiRtcInfo *rtc, struct Time *result, struct Time *t)
{
    u16 days = RtcGetDayCount(rtc);
    result->seconds = (rtc->second) - t->seconds;// used the bcd converter before
    result->minutes = (rtc->minute) - t->minutes;
    result->hours = (rtc->hour) - t->hours;
    result->days = days - t->days;

    if (result->seconds < 0)
    {
        result->seconds += SECONDS_PER_MINUTE;
        --result->minutes;
    }

    if (result->minutes < 0)
    {
        result->minutes += MINUTES_PER_HOUR;
        --result->hours;
    }

    if (result->hours < 0)
    {
        result->hours += HOURS_PER_DAY;
        --result->days;
    }
}

void RtcCalcLocalTime(void)
{
    RtcGetInfo(&sRtc);
    RtcCalcTimeDifference(&sRtc, &gLocalTime, &gSaveBlock2Ptr->localTimeOffset);
}


void FakeRtc_Reset(void)// should be handling "is this fucking real rtc dead"
{
#if OW_USE_FAKE_RTC
    memset(&gSaveBlock3Ptr->fakeRTC, 0, sizeof(gSaveBlock3Ptr->fakeRTC));
    gSaveBlock3Ptr->fakeRTC.dayOfWeek = gGen3Epoch.dayOfWeek;
    if (sErrorStatus & RTC_ERR_FLAG_MASK)
    {
        gSaveBlock3Ptr->fakeRTC.year = 0; // offset by gGen3Epoch.year
        gSaveBlock3Ptr->fakeRTC.month = gGen3Epoch.month;
        gSaveBlock3Ptr->fakeRTC.day = gGen3Epoch.day;
        gSaveBlock3Ptr->fakeRTC.dayOfWeek = gGen3Epoch.dayOfWeek;
    }
    else
    {
        RtcGetInfoReal(&sRtcreal);
        gSaveBlock3Ptr->fakeRTC.year = ConvertBcdToBinary(sRtcreal.year);
        gSaveBlock3Ptr->fakeRTC.month = ConvertBcdToBinary(sRtcreal.month);
        gSaveBlock3Ptr->fakeRTC.day = ConvertBcdToBinary(sRtcreal.day);
        gSaveBlock3Ptr->fakeRTC.minute = ConvertBcdToBinary(sRtcreal.minute);
        gSaveBlock3Ptr->fakeRTC.second = ConvertBcdToBinary(sRtcreal.second);
        assertf(FALSE, "truereset to yr %d", gSaveBlock3Ptr->fakeRTC.year);
    }
#endif
}



void RtcWriteTimeToSavefile(void)
{
    if (sErrorStatus & RTC_ERR_FLAG_MASK)
    {
        assertf(FALSE, "Error. here is error status: %d", sErrorStatus );
        return;
    }
    RtcGetInfoReal(&sRtcreal);
    struct Time diff;//zeroed
    diff.seconds = 0;
    diff.minutes = 0;
    diff.hours = 0;
    diff.days = 0;// we save only the current date in the month et cetera.  We ignore month.
    gSaveBlock3Ptr->LastSavedTimePresent = TRUE;
    RealRTC_CalcTimeDifference(&gSaveBlock3Ptr->LastSavedTime, &sRtcreal, &diff);// real minus diff gives current time
    //assertf(FALSE, "days %d", gSaveBlock3Ptr->LastSavedTime.days);
}

void RtcAddElapsedTimeToFakeRTC(void)
{
    if (sErrorStatus & RTC_ERR_FLAG_MASK || !gSaveBlock3Ptr->LastSavedTimePresent)
    {
        assertf(gSaveBlock3Ptr->LastSavedTimePresent, "unset. here is error status: %d", sErrorStatus );
        return;
    }
    RtcGetInfoReal(&sRtcreal);
    struct Time diff;
    
// if month is not matching then reset

    u32 month = ConvertBcdToBinary(sRtcreal.month);
    u32 year = ConvertBcdToBinary(sRtcreal.year);
    if (gSaveBlock3Ptr->fakeRTC.year < year || (gSaveBlock3Ptr->fakeRTC.year == year && gSaveBlock3Ptr->fakeRTC.month < month))
    {
        gSaveBlock3Ptr->fakeRTC.month = month;
        gSaveBlock3Ptr->fakeRTC.year = year;
        gSaveBlock3Ptr->fakeRTC.day = ConvertBcdToBinary(sRtcreal.day);
        gSaveBlock3Ptr->fakeRTC.minute = ConvertBcdToBinary(sRtcreal.minute);
        gSaveBlock3Ptr->fakeRTC.second = ConvertBcdToBinary(sRtcreal.second);
        assertf(FALSE, "reset to yr %d", gSaveBlock3Ptr->fakeRTC.year);
    }
    else
    {
        RealRTC_CalcTimeDifference(&diff, &sRtcreal, &gSaveBlock3Ptr->LastSavedTime);// real minus prev gives diff. We ignore month
        FakeRtc_AdvanceTimeBy(diff.days, diff.hours, diff.minutes, diff.seconds);
        //assertf(FALSE, "advanced secs %d", diff.seconds);
        //assertf(FALSE, "advanced mins %d", diff.minutes);
        //assertf(FALSE, "advanced days %d", diff.days);// Advac
    }
}

bool8 IsBetweenHours(s32 hours, s32 begin, s32 end)
{
    if (end < begin)
        return hours >= begin || hours < end;
    else
        return hours >= begin && hours < end;
}

enum TimeOfDay GetTimeOfDay(void)
{
    UpdateTimeOfDay(FALSE);
    return gTimeOfDay;
}

enum TimeOfDay GetTimeOfDayForDex(void)
{
    enum TimeOfDay timeOfDay = OW_TIME_OF_DAY_ENCOUNTERS ? GetTimeOfDay() : TIME_OF_DAY_DEFAULT;
    return GenConfigTimeOfDay(timeOfDay);
}

void RtcInitLocalTimeOffset(s32 hour, s32 minute)
{
    RtcCalcLocalTimeOffset(0, hour, minute, 0);
}

void RtcCalcLocalTimeOffset(s32 days, s32 hours, s32 minutes, s32 seconds)
{
    gLocalTime.days = days;
    gLocalTime.hours = hours;
    gLocalTime.minutes = minutes;
    gLocalTime.seconds = seconds;
    if (OW_USE_FAKE_RTC)
        FakeRtc_ManuallySetTime(gLocalTime.days, gLocalTime.hours, gLocalTime.minutes, seconds);
    RtcGetInfo(&sRtc);
    RtcCalcTimeDifference(&sRtc, &gSaveBlock2Ptr->localTimeOffset, &gLocalTime);
}

static void RealRTC_CalcTimeDifference(struct Time *result, struct SiiRtcInfo *t1, struct Time *t2)// This does the opposite of its equivalent function: it subtracts the provided struct Time from the siirtc, converting to the right format as it goes.
{
    result->seconds = ConvertBcdToBinary(t1->second) - t2->seconds;
    result->minutes = ConvertBcdToBinary(t1->minute) - t2->minutes;
    result->hours = ConvertBcdToBinary(t1->hour) - t2->hours;
    result->days = ConvertBcdToBinary(t1->day) - t2->days;

    if (result->seconds < 0)
    {
        result->seconds += SECONDS_PER_MINUTE;
        --result->minutes;
    }

    if (result->minutes < 0)
    {
        result->minutes += MINUTES_PER_HOUR;
        --result->hours;
    }

    if (result->hours < 0)
    {
        result->hours += HOURS_PER_DAY;
        --result->days;
    }

    if (result->days < 0)
    {
        result->days += sNumDaysInMonths[ConvertBcdToBinary(t1->month)];
        if (result->days < 0);
            result->days += 3;
    }

}


void CalcTimeDifference(struct Time *result, struct Time *t1, struct Time *t2)
{
    result->seconds = t2->seconds - t1->seconds;
    result->minutes = t2->minutes - t1->minutes;
    result->hours = t2->hours - t1->hours;
    result->days = t2->days - t1->days;

    if (result->seconds < 0)
    {
        result->seconds += SECONDS_PER_MINUTE;
        --result->minutes;
    }

    if (result->minutes < 0)
    {
        result->minutes += MINUTES_PER_HOUR;
        --result->hours;
    }

    if (result->hours < 0)
    {
        result->hours += HOURS_PER_DAY;
        --result->days;
    }
}

u32 RtcGetMinuteCount(void)
{
    RtcGetInfo(&sRtc);
    return (HOURS_PER_DAY * MINUTES_PER_HOUR) * RtcGetDayCount(&sRtc) + MINUTES_PER_HOUR * sRtc.hour + sRtc.minute;
}

u32 RtcGetLocalDayCount(void)
{
    return RtcGetDayCount(&sRtc);
}


void FormatDecimalTimeWithoutSeconds(u8 *txtPtr, s8 hour, s8 minute, bool32 is24Hour)
{
    if (is24Hour)
    {
        txtPtr = ConvertIntToDecimalStringN(txtPtr, hour, STR_CONV_MODE_LEADING_ZEROS, 2);
        *txtPtr++ = CHAR_COLON;
        txtPtr = ConvertIntToDecimalStringN(txtPtr, minute, STR_CONV_MODE_LEADING_ZEROS, 2);
    }
    else
    {
        if (hour == 0)
            txtPtr = ConvertIntToDecimalStringN(txtPtr, 12, STR_CONV_MODE_LEADING_ZEROS, 2);
        else if (hour < 13)
            txtPtr = ConvertIntToDecimalStringN(txtPtr, hour, STR_CONV_MODE_LEADING_ZEROS, 2);
        else
            txtPtr = ConvertIntToDecimalStringN(txtPtr, hour - 12, STR_CONV_MODE_LEADING_ZEROS, 2);

        *txtPtr++ = CHAR_COLON;
        txtPtr = ConvertIntToDecimalStringN(txtPtr, minute, STR_CONV_MODE_LEADING_ZEROS, 2);
        txtPtr = StringAppend(txtPtr, gText_Space);
        if (hour < 12)
            txtPtr = StringAppend(txtPtr, sText_AM);
        else
            txtPtr = StringAppend(txtPtr, sText_PM);
    }

    *txtPtr++ = EOS;
    *txtPtr = EOS;
}

u16 GetFullYear(void)
{
    struct DateTime dateTime;
    RtcCalcLocalTime();
    ConvertTimeToDateTime(&dateTime, &gLocalTime);

    return dateTime.year;
}

enum Month GetMonth(void)
{
    struct DateTime dateTime;
    RtcCalcLocalTime();
    ConvertTimeToDateTime(&dateTime, &gLocalTime);

    return dateTime.month;
}

u8 GetDay(void)
{
    struct DateTime dateTime;
    RtcCalcLocalTime();
    ConvertTimeToDateTime(&dateTime, &gLocalTime);

    return dateTime.day;
}

enum Weekday GetDayOfWeek(void)
{
    struct DateTime dateTime;
    RtcCalcLocalTime();
    ConvertTimeToDateTime(&dateTime, &gLocalTime);

    return dateTime.dayOfWeek;
}

enum TimeOfDay GenConfigTimeOfDay(enum TimeOfDay timeOfDay)
{
    if (timeOfDay >= TIME_LAST)
        return timeOfDay;

    switch (OW_TIMES_OF_DAY)
    {
    case GEN_3:
        if (timeOfDay == TIME_MORNING || timeOfDay == TIME_EVENING)
            timeOfDay++;
        break;
    case GEN_2:
    case GEN_4:
        if (timeOfDay == TIME_EVENING)
            timeOfDay++;
        break;
    }

    return timeOfDay;
}

enum TimeOfDay TryIncrementTimeOfDay(enum TimeOfDay timeOfDay)
{
    timeOfDay = timeOfDay == TIME_LAST ? TIME_FIRST : timeOfDay + 1;
    return GenConfigTimeOfDay(timeOfDay);
}

enum TimeOfDay TryDecrementTimeOfDay(enum TimeOfDay timeOfDay)
{
    timeOfDay = timeOfDay == TIME_FIRST ? TIME_LAST : timeOfDay - 1;
    return GenConfigTimeOfDay(timeOfDay);
}
