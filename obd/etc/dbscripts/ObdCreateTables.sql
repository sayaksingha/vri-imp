--  @(#) $Id: ObdCreateTables.sql,v 1.1.4.3 2016/04/12 21:59:47 shijuc Exp $
/*==============================================================*/
/* DBMS name:      MySQL 5.0                                    */
/* Created on:     22-08-2013 12:57:45                          */
/*==============================================================*/


drop table if exists OBD_ALERT_EMAIL_DETAILS;

drop table if exists OBD_ALERT_MASTER;

drop table if exists OBD_ALERT_SMS_DETAILS;

drop table if exists OBD_BL_MAST;

drop table if exists OBD_CAMPAIGN_MAST;

drop table if exists OBD_CLIENT_MAST;

drop table if exists OBD_CLI_DETAILS;

drop table if exists OBD_DL_DETAILS;

drop table if exists OBD_DL_MAST;

drop table if exists OBD_GMT_TIMEZONE;

drop table if exists OBD_HOLIDAY_DETAILS;

drop table if exists OBD_HOLIDAY_MAST;

drop table if exists OBD_QL_TYPE1;

drop table if exists OBD_QL_TYPE2_DETAILS;

drop table if exists OBD_QL_TYPE2_MAST;

drop table if exists OBD_QL_TYPE3_DETAILS;

drop table if exists OBD_QL_TYPE3_MAST;

drop table if exists OBD_RETRY_POLICY;

drop table if exists OBD_SCHEDULE;

drop table if exists OBD_SCHEDULE_ATTEMPT;

drop table if exists OBD_SCHEDULE_HISTORY;

drop table if exists OBD_TIME_ZONE_DETAILS;

drop table if exists OBD_TIME_ZONE_MAST;

/*==============================================================*/
/* User: OBD                                                    */
/*==============================================================*/
use ivr;

/*==============================================================*/
/* Table: OBD_ALERT_EMAIL_DETAILS                               */
/*==============================================================*/
create table OBD_ALERT_EMAIL_DETAILS
(
   EVENT_NO             int,
   EMAIL_DCS            int,
   EMAIL_ORIG_ID        VARCHAR(21),
   EMAIL_SUBJECT        VARCHAR(50),
   EMAIL_BODY           blob(700),
   EMAIL_FOOTER         blob(100),
   ALERT_SUPER          int,
   ALERT_ADMIN          int
);

/*==============================================================*/
/* Table: OBD_ALERT_MASTER                                      */
/*==============================================================*/
create table OBD_ALERT_MASTER
(
   EVENT_NO             int not null,
   EVENT_NAME           varchar(25),
   DESCRIPTION          varchar(500) comment 'It should have information as below example.
            %PARAM1% - Client Name
            %PARAM2% - Expiry date',
   SUPPORTED_CLIENTS    int,
   GUI_DISP_ORDER       int,
   STATUS               int comment 'Status 1 indicates that the alert event is enabled by the customer else its disabled.',
   primary key (EVENT_NO)
);

/*==============================================================*/
/* Table: OBD_ALERT_SMS_DETAILS                                 */
/*==============================================================*/
create table OBD_ALERT_SMS_DETAILS
(
   EVENT_NO             int,
   SMS_DCS              int,
   SMS_OA               VARCHAR(21),
   SMS_OT               int,
   SMS_NP               int,
   SMS_MSG              blob(700),
   ALERT_SUPER          int,
   ALERT_ADMIN          int
);

/*==============================================================*/
/* Table: OBD_BL_MAST                                           */
/*==============================================================*/
create table OBD_BL_MAST
(
   CLIENT_ID            int not null,
   DEST_NUM             varchar(20) not null,
   BL_WL_FLAG           tinyint default 0 comment '0: Whitelist, 1: Blacklist',
   BL_REASON            varchar(100),
   BL_DATE              datetime,
   BL_ADD_USER_ID       int,
   primary key (CLIENT_ID, DEST_NUM)
)
comment = "OBD Client-wise Subscriber Master Info";

/*==============================================================*/
/* Table: OBD_CAMPAIGN_MAST                                     */
/*==============================================================*/
create table OBD_CAMPAIGN_MAST
(
   CLIENT_ID            int,
   CAMP_ID              int not null auto_increment,
   CAMP_NAME            varchar(30) not null,
   CAMP_DESCRIPTION     varchar(100),
   CREATION_DATE        datetime,
   LAST_UPDATE_DATE     datetime,
   CAMP_STATUS          tinyint default -1 comment '0-CREATED, 1-SCHEDULED, 2-ACTIVE, 3-IN-ACTIVE, 4-PAUSED, 5-COMPLETED, 6-EXPIRED, 7 - ARCHIEVED, 8-DELETED, 9-RESCHEDULED',
   CAMP_TYPE            tinyint default 0 comment '0-UNKNOWN, 1-VXML, 2-QL1(SingleFile), 3-QL2 (Canned OBD), 4-QL3(VAS Campaign)',
   CAMP_APPL_ID         int default 0 comment 'Application ID wrt CAMP_TYPE, VXML_APP_ID, QL1_APP_ID, QL2_APP_ID, etc',
   CALLER_ID            varchar(20),
   GMT_TIME_ZONE_FLAG   tinyint default 0 comment 'GMT Time Zone Check is required or not',
   START_TIME           datetime,
   CONTROL_TIME         datetime,
   END_TIME             datetime,
   LAUNCH_TIME          datetime,
   REC_FLAG             tinyint default 0,
   REC_FILE_FORMAT      varchar(30) default 'WAV',
   RETRY_POLICY_ID      int default -1,
   CAMP_QUOTA           int default 0 comment '(in seconds)',
   CALL_LIMIT           int default 0,
   USED_QUOTA           int default 0,
   LIST_ID              int default NULL,
   LIST_REC_COUNT       int default 0,
   DIALLED_COUNT        int default 0,
   FIRST_ATTEMPT_COUNT  int default 0,
   SUCCESS_COUNT        int default 0,
   FAILURE_COUNT        int default 0,
   CALLS_IN_PROGRESS    int default 0,
   SEQUENCE             int default 0,
   ALERT_EVENTS         varchar(100) default '0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000',
   ALERT_FLAG           varchar(20) default '00000000000000000000' comment 'Alert Flag: Each character represents an Alert, which has been set by AlertMgr.',
   DISP_ACTIVE          smallint(6) DEFAULT '0' COMMENT 'Dispatcher for the campaign is active or not; 1- Active 0 - InActive',
   primary key (CAMP_ID)
)
comment = "OBD Campaign Master Information";

/*==============================================================*/
/* Table: OBD_CLIENT_MAST                                       */
/*==============================================================*/
create table OBD_CLIENT_MAST
(
   CLIENT_ID            int not null auto_increment,
   CLIENT_NAME          varchar(20),
   EMAIL_ID             varchar(100),
   PHONE_NUM            varchar(20),
   QUOTA_TYPE           char default 'P' comment 'Quota Type - ''R'' : Reserved Quota, ''P'': Pooled Quota',
   CALL_LIMIT           int default 1 comment 'Maximum Simultaneous Calls for Pooled Quota, Reserved Lines for Reserved Quota',
   ALLOCATED_QUOTA      int default 0 comment 'Allocate Quota (in Seconds)',
   AVAILABLE_QUOTA      int default 0 comment 'Available Quota (in Seconds)',
   ADD_TO_CURRENT_QUOTA int default 0 comment 'Additional Quota, which has to be added to current Available Quota, will be reseted after Quota Reset Interval',
   QUOTA_RESET_INTERVAL int default 1 comment 'DAILY  = 1,  WEEKLY = 2, MONTHLY  = 3, DAILY_WEEKLY  = 4, DAILY_MONTHLY = 5''',
   CREATION_DATE        date,
   ACTIVATION_DATE      date,
   EXPIRY_DATE          date,
   RENEWAL_FLAG         tinyint default 0,
   TIME_ZONE_FLAG       tinyint default 0 comment 'Time Frames supported or not, If not client can broadcast any time(24 Hrs)',
   GMT_TIME_ZONE_FLAG   tinyint default 0 comment 'GMT Time Zone Check is supported or not',
   HOLIDAY_FLAG         tinyint default 0,
   RETRY_POLICY_FLAG    tinyint default 0,
   CLIENT_STATUS        tinyint default 0 comment 'ACTIVE=0, INACTIVE=1, DELETED=2, SUSPENDED=3, CREATED=4',
   INACTIVE_REASON      tinyint default 0 comment 'ACTIVE CLIENT  =  0, INACTIVE_ON_NO_QUOTA =  1, INACTIVE_ON_EXPIRY =  2',
   PRIORITY             tinyint default 0 comment '0 - Normal; 1 - Important ; 2 - Urgent ; 3 - Emergency',
   PASSWORD             varchar(50) comment 'Encrypted Password',
   ALERT_EVENTS         varchar(100) default '0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000' comment 'NONE=0, QUOTA_LIMITS_REACHED=1, ACCOUNT_EXPIRY=2',
   ALERT_MODE           tinyint default 0 comment 'Alert Notification : NONE=0, SMS=1, MAIL=2, IVR=4',
   ALERT_FLAG           varchar(20) default '00000000000000000000' comment 'Alert Flag: Each character represents an Alert, which has been set by AlertMgr.',
   LIMIT_CONTROL        smallint default 0 comment '1 =  Enables Quota  ;  0 =  Disables  Quota',
   THRESHOLD_PERCENTAGE int default 75 comment 'Quota Percentage at which the Alert has to be sent for the Configured Numbers/Emails',
   IN_PROGRESS          int default 0 comment 'Count of In-Progress campaigns',
   primary key (CLIENT_ID)
)
comment = "OBD Client Master Information";

/*==============================================================*/
/* Table: OBD_CLI_DETAILS                                       */
/*==============================================================*/
create table OBD_CLI_DETAILS
(
   CLIENT_ID            int not null,
   CALLER_ID            varchar(20) not null,
   IS_DEFAULT           tinyint default 0 comment '0: Not Default, 1: Default',
   CLI_DATE             datetime,
   CLI_ADD_USER_ID      int,
   primary key (CLIENT_ID, CALLER_ID)
)
comment = "OBD Client Caller ID Details";

/*==============================================================*/
/* Table: OBD_DL_DETAILS                                        */
/*==============================================================*/
create table OBD_DL_DETAILS
(
   DL_ID                int,
   DEST_NUMBER          varchar(20),
   DL_PARAM1            varchar(30),
   DL_PARAM5            varchar(30),
   DL_PARAM4            varchar(30),
   DL_PARAM3            varchar(30),
   DL_PARAM2            varchar(30)
)
comment = "OBD Distribution List Details (Number and Params)";

/*==============================================================*/
/* Table: OBD_DL_MAST                                           */
/*==============================================================*/
create table OBD_DL_MAST
(
   DL_ID                int not null auto_increment,
   CLIENT_ID            int,
   DL_TYPE              tinyint default 2 comment '0: NONE, 1: MSISDN, 2: LIST, 3: FILE',
   DL_NAME              varchar(20) not null,
   NO_OF_PARAM          tinyint default 0,
   DL_DESCRIPTION       varchar(100),
   DL_CREATION_DATE     datetime,
   DL_LAST_UPDATE_DATE  datetime,
   DL_LAST_CALL_DATE    datetime,
   MIN_TIME_ZONE        decimal,
   MAX_TIME_ZONE        decimal,
   DL_STATUS            tinyint default 0 comment '0-ACTIVE, 1-INACTIVE, 2-IN-USE, 3-DELETED',
   primary key (DL_ID)
)
comment = "OBD Distribution List Master Info";

/*==============================================================*/
/* Table: OBD_GMT_TIMEZONE                                      */
/*==============================================================*/
create table OBD_GMT_TIMEZONE
(
   TZ_ID                int not null,
   TZ_NAME              varchar(30),
   TIME_ZONE            decimal,
   TZ_DESCRIPTION       varchar(100),
   TZ_COUNTRY           varchar(50),
   primary key (TZ_ID)
)
comment = "GMT: Greenwich Mean Time - World Time / Time in every Time Zone";

/*==============================================================*/
/* Table: OBD_HOLIDAY_DETAILS                                   */
/*==============================================================*/
create table OBD_HOLIDAY_DETAILS
(
   HOLIDAY_DET_ID       int not null auto_increment,
   HOLIDAY_ID           int,
   CLIENT_ID            int,
   primary key (HOLIDAY_DET_ID)
);

/*==============================================================*/
/* Table: OBD_HOLIDAY_MAST                                      */
/*==============================================================*/
create table OBD_HOLIDAY_MAST
(
   HOLIDAY_ID           int not null auto_increment,
   HOLIDAY_DATE         date,
   DESCRIPTION          varchar(20),
   primary key (HOLIDAY_ID)
);

/*==============================================================*/
/* Table: OBD_QL_TYPE1                                          */
/*==============================================================*/
create table OBD_QL_TYPE1
(
   CLIENT_ID            int,
   QL_APP_ID            int not null auto_increment,
   AUDIO_FILE           varchar(150),
   DTMF_ENABLED         tinyint,
   VXML_APP_DIR         varchar(150),
   STATUS               tinyint comment '0-uploaded, 1-InProgress, 2-Active (VXML application created)',
   primary key (QL_APP_ID)
)
comment = "Details for OBD Quick launch Type-1 (Plain OBD) Campaign";

/*==============================================================*/
/* Table: OBD_QL_TYPE2_DETAILS                                  */
/*==============================================================*/
create table OBD_QL_TYPE2_DETAILS
(
   QL_APP_ID            int not null,
   SEQUENCE_NUM         tinyint,
   PROMPT_TYPE          tinyint default 0 comment 'Prompt Type : 0-AudioFile, 1-Parameter',
   PROMPT_NAME          varchar(200) comment 'Full Audio file name & Path or Parameter Number (like 1, 2 etc.)',
   PARAM_FORMAT         varchar(50),
   primary key (QL_APP_ID, SEQUENCE_NUM)
)
comment = "OBD Quick launch Type-2 (Canned OBD) Campaign Detaild Prompt Sequence Info";

/*==============================================================*/
/* Table: OBD_QL_TYPE2_MAST                                     */
/*==============================================================*/
create table OBD_QL_TYPE2_MAST
(
   CLIENT_ID            int,
   QL_APP_ID            int not null auto_increment,
   QL_APP_NAME          varchar(50),
   VXML_APP_DIR         varchar(150),
   LANGUAGE_ID          int,
   NUM_OF_PROMPTS       tinyint,
   PARAM_COUNT          tinyint,
   STATUS               tinyint comment '0-uploaded, 1-InProgress, 2-Active (VXML application created)',
   primary key (QL_APP_ID)
)
comment = "OBD Quick launch Type-2 (Canned OBD) Campaign Master Info";

/*==============================================================*/
/* Table: OBD_QL_TYPE3_DETAILS                                  */
/*==============================================================*/
create table OBD_QL_TYPE3_DETAILS
(
   QL_APP_ID            int not null,
   SEQUENCE_NUM         tinyint,
   PROMPT               varchar(150) default '0' comment 'Full Audio file name & Path for the prompt to be played',
   DTMF                 varchar(1) comment 'Full Audio file name & Path or Parameter Number (like PARAM_1, PARAM_2 etc.)',
   SHORT_CODE           varchar(20),
   KEYWORD              varchar(140),
   CONFIRMATION_PROMPT  varchar(150) comment 'Full Audio file name & Path fro Confirmation Prompt',
   primary key (QL_APP_ID, SEQUENCE_NUM)
)
comment = "OBD Quick launch Type-3 (VAS OBD) Campaign Detaild Prompt Sequence Info";

/*==============================================================*/
/* Table: OBD_QL_TYPE3_MAST                                     */
/*==============================================================*/
create table OBD_QL_TYPE3_MAST
(
   CLIENT_ID            int,
   QL_APP_ID            int not null auto_increment,
   QL_APP_NAME          varchar(50),
   VXML_APP_DIR         varchar(150),
   LANGUAGE_ID          int,
   WELCOME_PROMPT       varchar(150) comment 'Full Audio file name & Path',
   NUM_OF_PROMPTS       tinyint,
   REPROMPT_ATTEMPTS    tinyint,
   INVALID_PROMPT       varchar(150) comment 'Full Audio file name & Path',
   NOINPUT_PROMPT       varchar(150) comment 'Full Audio file name & Path',
   STATUS               tinyint comment '0-uploaded, 1-InProgress, 2-Active (VXML application created)',
   primary key (QL_APP_ID)
)
comment = "OBD Quick launch Type-3 (Provisioning OBD) Campaign Master Info";

/*==============================================================*/
/* Table: OBD_RETRY_POLICY                                      */
/*==============================================================*/
create table OBD_RETRY_POLICY
(
   RETRY_POLICY_ID      int not null auto_increment,
   CLIENT_ID            int,
   POLICY_NAME          varchar(20),
   POLICY_DESC          varchar(50),
   NUM_OF_ATTEMPTS      int default 0,
   NO_ANSWER_AT1        int,
   NO_ANSWER_AT3        int,
   NO_ANSWER_AT4        int,
   NO_ANSWER_AT2        int,
   NO_ANSWER_AT5        int,
   NOT_REACH_AT1        int,
   NOT_REACH_AT2        int,
   NOT_REACH_AT3        int,
   NOT_REACH_AT4        int,
   NOT_REACH_AT5        int,
   SUBS_BUSY_AT1        int,
   SUBS_BUSY_AT2        int,
   SUBS_BUSY_AT3        int,
   SUBS_BUSY_AT4        int,
   SUBS_BUSY_AT5        int,
   SWITCH_OFF_AT1       int,
   SWITCH_OFF_AT2       int,
   SWITCH_OFF_AT3       int,
   SWITCH_OFF_AT4       int,
   SWITCH_OFF_AT5       int,
   primary key (RETRY_POLICY_ID)
)
comment = "OBD Retry Policy Details for OBD Clients";

/*==============================================================*/
/* Table: OBD_SCHEDULE                                          */
/*==============================================================*/
create table OBD_SCHEDULE
(
   SCHEDULE_ID          int not null auto_increment,
   CAMP_ID              int,
   SCHEDULE_MODE        tinyint default 0 comment '0-INTERNAL, 1-GUI, 2-API, 3-SMS',
   START_TIME           datetime,
   END_TIME             datetime,
   DISPATCH_TIME        datetime,
   CALL_ATTEMPTS        int default 0,
   CALLER_ID            varchar(20),
   DIAL_NUMBER          varchar(20),
   PARAM_1              varchar(30) default NULL,
   PARAM_2              varchar(30) default NULL,
   PARAM_3              varchar(30) default NULL,
   PARAM_4              varchar(30) default NULL,
   PARAM_5              varchar(30) default NULL,
   SCHEDULE_STATUS      tinyint default 0 comment '0-SCHEDULED, 1-IN-PROGRESS, 2-COMPLETE, 3-FAILED, 4-PAUSED, 5-EXPIRED',
   ERROR_ID             int default 0,
   CALL_DURATION        int default 0,
   SETUP_DURATION       int default 0,
   DTMF_RCVD            varchar(20),
   DEVICE_STATUS        tinyint default 0 comment 'Device Status- 0:UNKNOWN, 1:HUMAN, 2:ANSWERING_MACHINE, 3: FAX_MACHINE',
   primary key (SCHEDULE_ID)
)
comment = "OBD Schedule Table holds the call details to be dispatched";

/*==============================================================*/
/* Table: OBD_SCHEDULE_ATTEMPT                                  */
/*==============================================================*/
create table OBD_SCHEDULE_ATTEMPT
(
   SCHEDULE_ID          int,
   START_TIME           datetime,
   END_TIME             datetime,
   DISPATCH_TIME        datetime,
   CALL_DURATION        int,
   CALL_ATTEMPTS        int,
   SCHEDULE_STATUS      tinyint,
   ERROR_ID             int,
   DTMF_RCVD            varchar(20),
   DEVICE_STATUS        tinyint default 0 comment 'Device Status- 0:NONE, 1:HUMAN, 2:ANSWERING_MACHINE, 3: FAX_MACHINE'
)
comment = "OBD Schedule Retry Table holds all the Call attempts with the result made for given schedule";

/*==============================================================*/
/* Table: OBD_SCHEDULE_HISTORY                                  */
/*==============================================================*/
create table OBD_SCHEDULE_HISTORY
(
   SCHEDULE_ID          int not null auto_increment,
   CAMP_ID              int,
   SCHEDULE_MODE        tinyint default 0 comment '0-INTERNAL, 1-GUI, 2-API, 3-SMS',
   START_TIME           datetime,
   END_TIME             datetime,
   DISPATCH_TIME        datetime,
   CALL_ATTEMPTS        int default 0,
   CALLER_ID            varchar(20),
   DIAL_NUMBER          varchar(20),
   PARAM_1              varchar(30) default NULL,
   PARAM_2              varchar(30) default NULL,
   PARAM_3              varchar(30) default NULL,
   PARAM_4              varchar(30) default NULL,
   PARAM_5              varchar(30) default NULL,
   SCHEDULE_STATUS      tinyint default 0 comment '0-SCHEDULED, 1-IN-PROGRESS, 2-COMPLETE, 3-FAILED, 4-PAUSED, 5-EXPIRED',
   ERROR_ID             int default 0,
   CALL_DURATION        int default 0,
   SETUP_DURATION       int default 0,
   DTMF_RCVD            varchar(20),
   DEVICE_STATUS        tinyint default 0 comment 'Device Status- 0:UNKNOWN, 1:HUMAN, 2:ANSWERING_MACHINE, 3: FAX_MACHINE',
   primary key (SCHEDULE_ID)
)
comment = "OBD Schedule Table holds the call details to be dispatched";

/*==============================================================*/
/* Table: OBD_TIME_ZONE_DETAILS                                 */
/*==============================================================*/
create table OBD_TIME_ZONE_DETAILS
(
   TZNO                 int,
   CLIENT_ID            int
);

/*==============================================================*/
/* Table: OBD_TIME_ZONE_MAST                                    */
/*==============================================================*/
create table OBD_TIME_ZONE_MAST
(
   TZNO                 int not null auto_increment,
   TZNAME               varchar(50),
   STARTTIME            datetime,
   ENDTIME              datetime,
   primary key (TZNO)
);

alter table OBD_ALERT_EMAIL_DETAILS add constraint FK_REFERENCE_18 foreign key (EVENT_NO)
      references OBD_ALERT_MASTER (EVENT_NO) on delete cascade on update cascade;

alter table OBD_ALERT_SMS_DETAILS add constraint FK_REFERENCE_17 foreign key (EVENT_NO)
      references OBD_ALERT_MASTER (EVENT_NO) on delete cascade on update cascade;

alter table OBD_BL_MAST add constraint FK_OBD_SUBS_MAST_CLIENT_ID foreign key (CLIENT_ID)
      references OBD_CLIENT_MAST (CLIENT_ID) on delete cascade on update cascade;

alter table OBD_CAMPAIGN_MAST add constraint FK_CAMP_CLIENT_ID foreign key (CLIENT_ID)
      references OBD_CLIENT_MAST (CLIENT_ID) on delete cascade on update cascade;

alter table OBD_CAMPAIGN_MAST add constraint FK_CAMP_MAST_LIST_ID foreign key (LIST_ID)
      references OBD_DL_MAST (DL_ID) on delete cascade on update cascade;

alter table OBD_CAMPAIGN_MAST add constraint FK_OBD_CAMPAIGN_MAST_RET_POLICY_ID foreign key (RETRY_POLICY_ID)
      references OBD_RETRY_POLICY (RETRY_POLICY_ID) on delete cascade on update cascade;

alter table OBD_CLI_DETAILS add constraint FK_CLI_DET_CLIENT_ID foreign key (CLIENT_ID)
      references OBD_CLIENT_MAST (CLIENT_ID) on delete cascade on update cascade;

alter table OBD_DL_DETAILS add constraint FK_OBD_DL_DET_DL_ID foreign key (DL_ID)
      references OBD_DL_MAST (DL_ID) on delete cascade on update cascade;

alter table OBD_DL_MAST add constraint FK_OBD_DL_MAST_CLIENT_ID foreign key (CLIENT_ID)
      references OBD_CLIENT_MAST (CLIENT_ID) on delete cascade on update cascade;

alter table OBD_HOLIDAY_DETAILS add constraint FK_HOLIDAY_DET_CLIENT_ID foreign key (CLIENT_ID)
      references OBD_CLIENT_MAST (CLIENT_ID) on delete cascade on update cascade;

alter table OBD_HOLIDAY_DETAILS add constraint FK_HOLIDAY_DET_HOLIDAY_ID foreign key (HOLIDAY_ID)
      references OBD_HOLIDAY_MAST (HOLIDAY_ID) on delete cascade on update cascade;

alter table OBD_QL_TYPE2_DETAILS add constraint FK_QL_TYPE2_APP_ID foreign key (QL_APP_ID)
      references OBD_QL_TYPE2_MAST (QL_APP_ID) on delete cascade on update cascade;

alter table OBD_QL_TYPE3_DETAILS add constraint FK_QL_TYPE3_APP_ID foreign key (QL_APP_ID)
      references OBD_QL_TYPE3_MAST (QL_APP_ID) on delete cascade on update cascade;

alter table OBD_RETRY_POLICY add constraint FK_OBD_RETRY_POLICY_CLIENT_ID foreign key (CLIENT_ID)
      references OBD_CLIENT_MAST (CLIENT_ID) on delete cascade on update cascade;

alter table OBD_SCHEDULE add constraint FK_OBD_SCHEDULE_CAMP_ID foreign key (CAMP_ID)
      references OBD_CAMPAIGN_MAST (CAMP_ID) on delete cascade on update cascade;

alter table OBD_SCHEDULE_ATTEMPT add constraint FK_OBD_SCHEDULE_RETRY_SCHEDULE_ID foreign key (SCHEDULE_ID)
      references OBD_SCHEDULE (SCHEDULE_ID) on delete cascade on update cascade;

alter table OBD_TIME_ZONE_DETAILS add constraint FK_TIME_ZONE_DET_CLIENT_ID foreign key (CLIENT_ID)
      references OBD_CLIENT_MAST (CLIENT_ID) on delete cascade on update cascade;

alter table OBD_TIME_ZONE_DETAILS add constraint FK_TIME_ZONE_DET_TZNO foreign key (TZNO)
      references OBD_TIME_ZONE_MAST (TZNO) on delete cascade on update cascade;

CREATE INDEX `OBD_SCHEDULE_STATUS` USING BTREE ON OBD_SCHEDULE (SCHEDULE_STATUS);

