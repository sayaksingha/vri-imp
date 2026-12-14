const MAX_PARAM_LEN = 50;
const MAX_ALERT_PARAM_LEN = 20;
const MAX_ALERT_PARAMS = 10;

enum alertEvent 
{
   OBD_ALRT_EVT_NONE = 0,
   OBD_ALERT_CLNT_QUOTA_NOT_AVAILABLE = 81,
   OBD_ALERT_CAMP_QUOTA_NOT_AVAILABLE = 82,
   OBD_ALERT_THRESHOLD_REACHED = 2,
   OBD_ALERT_QUOTA_ADDED = 3,
   OBD_ALERT_ACCOUNT_EXPIRY = 4,
   OBD_ALERT_ACCOUNT_RENEWAL = 5,
   OBD_ALERT_ACCOUNT_CREATION = 7,
   OBD_ALERT_ACCOUNT_DELETION = 8,
   OBD_ALERT_CAMP_STARTED = 51,
   OBD_ALERT_CAMP_ON_25_PERCENT = 52,
   OBD_ALERT_CAMP_ON_50_PERCENT = 53,
   OBD_ALERT_CAMP_ON_75_PERCENT = 54,
   OBD_ALERT_CAMP_COMPLETED = 55,
   OBD_ALERT_CAMP_STOPPED_FORCE = 56,
   OBD_ALERT_CAMP_PAUSED_FORCE = 58,
   OBD_ALERT_CAMP_STOPPED_TIMEZONE = 59,
   OBD_ALERT_CAMP_RESTARTED = 62,
   OBD_ALERT_CAMP_STOPPED_ON_EXPIRY = 64
};

enum notiType
{
   OBD_NONE = 0,
   OBD_SMS = 1,
   OBD_EMAIL = 2,
   OBD_IVR   = 4
};

struct TextString
{
   char  str[21];
};

struct ObdRpcAlertMsg
{
   int         clientId;
   int         maxIndex;
   alertEvent  alert_evt;
   notiType    noti_type;
   TextString        param[10];
};

program OBD_REQ {
   version OBD_REQ_V1 {
      int REQ_Q_OPERATION(ObdRpcAlertMsg) = 1;
   } = 1;
} = 0x24444444;

