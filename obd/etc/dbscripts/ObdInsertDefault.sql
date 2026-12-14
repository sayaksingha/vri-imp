--  @(#) $Id: ObdInsertDefault.sql,v 1.1.4.3 2016/04/12 21:59:48 shijuc Exp $
-- -------------------------------------------------------------------
-- IVR_CONFIG_MAIN -- IVR Config Values                              -
-- -------------------------------------------------------------------
INSERT INTO IVR_CONFIG_MAIN(CONFIG_KEY,
                                CONFIG_TYPE,
                                FIELD_TYPE,
                                MIN_VAL,
                                MAX_VAL,
                                DEF_VAL,
                                VALUE,
                                GUI_TXT,
                                HELP_TXT,
                                MODIFIED_DATE,
                                MODIFIED_USER,
                                DISP_ORDER,
                                GROUP_VAL)
VALUES ('SYS_OBD_AGE_FACTOR',
        'S',
        'T',
        '0',
        '4',
        '0.5',
        '0.5',
        'Aging Factor',
        'Aging Factor',
        NULL,
        'admin',
        1,
        '2');

INSERT INTO IVR_CONFIG_MAIN(CONFIG_KEY,
                                CONFIG_TYPE,
                                FIELD_TYPE,
                                MIN_VAL,
                                MAX_VAL,
                                DEF_VAL,
                                VALUE,
                                GUI_TXT,
                                HELP_TXT,
                                MODIFIED_DATE,
                                MODIFIED_USER,
                                DISP_ORDER,
                                GROUP_VAL)
VALUES ('SYS_OBD_AVG_CALL_DUR',
        'N',
        'T',
        '10',
        '1000',
        '30',
        '10',
        'OBD AVG Call Duration',
        'OBD AVG Call Duration',
        NULL,
        'admin',
        1,
        '2');

INSERT INTO IVR_CONFIG_MAIN(CONFIG_KEY,
                                CONFIG_TYPE,
                                FIELD_TYPE,
                                MIN_VAL,
                                MAX_VAL,
                                DEF_VAL,
                                VALUE,
                                GUI_TXT,
                                HELP_TXT,
                                MODIFIED_DATE,
                                MODIFIED_USER,
                                DISP_ORDER,
                                GROUP_VAL)
VALUES ('SYS_OBD_CALL_DUR_CONSIDERATION',
        'S',
        'L',
        '0',
        '3',
        '1',
        '1',
        'Call Duration Consideration - SetUp Duration',
        'Call Duration Consideration',
        NULL,
        'admin',
        5,
        '2');

INSERT INTO IVR_CONFIG_MAIN(CONFIG_KEY,
                                CONFIG_TYPE,
                                FIELD_TYPE,
                                MIN_VAL,
                                MAX_VAL,
                                DEF_VAL,
                                VALUE,
                                GUI_TXT,
                                HELP_TXT,
                                MODIFIED_DATE,
                                MODIFIED_USER,
                                DISP_ORDER,
                                GROUP_VAL)
VALUES ('SYS_OBD_CHANNEL_RESET_INTERVAL',
        'N',
        'T',
        '1',
        '86400',
        '1800',
        '1800',
        NULL,
        NULL,
        NULL,
        'admin',
        0,
        'Unchecked');

INSERT INTO IVR_CONFIG_MAIN(CONFIG_KEY,
                                CONFIG_TYPE,
                                FIELD_TYPE,
                                MIN_VAL,
                                MAX_VAL,
                                DEF_VAL,
                                VALUE,
                                GUI_TXT,
                                HELP_TXT,
                                MODIFIED_DATE,
                                MODIFIED_USER,
                                DISP_ORDER,
                                GROUP_VAL)
VALUES ('SYS_OBD_NUM_OF_CHANNELS',
        'N',
        'T',
        '0',
        '1000',
        '2',
        '10',
        'OBD Number of Channels',
        'OBD Number of Channels as allocated by IVR',
        NULL,
        NULL,
        0,
        '2');

INSERT INTO IVR_CONFIG_MAIN(CONFIG_KEY,
                                CONFIG_TYPE,
                                FIELD_TYPE,
                                MIN_VAL,
                                MAX_VAL,
                                DEF_VAL,
                                VALUE,
                                GUI_TXT,
                                HELP_TXT,
                                MODIFIED_DATE,
                                MODIFIED_USER,
                                DISP_ORDER,
                                GROUP_VAL)
VALUES ('SYS_OBD_OVER_LOAD_RESERVED_CHANNEL_POOL',
        'N',
        'L',
        '0',
        '1',
        '0',
        '0',
        'Allocate Free Reserved Channels for Pooled Client Types',
        '(0 - Do not Allocate, 1- Allocate)',
        NULL,
        'admin',
        6,
        '2');

INSERT INTO IVR_CONFIG_MAIN(CONFIG_KEY,
                                CONFIG_TYPE,
                                FIELD_TYPE,
                                MIN_VAL,
                                MAX_VAL,
                                DEF_VAL,
                                VALUE,
                                GUI_TXT,
                                HELP_TXT,
                                MODIFIED_DATE,
                                MODIFIED_USER,
                                DISP_ORDER,
                                GROUP_VAL)
VALUES ('SYS_OBD_PERCENTAGE_OF_RESERVED_CHANNELS',
        'N',
        'T',
        '0',
        '100',
        '40',
        '50',
        'OBD Reserved Channels',
        'OBD Reserved Channels in Percentage of Total OBD Channels',
        NULL,
        'admin',
        3,
        '2');

INSERT INTO IVR_CONFIG_MAIN(CONFIG_KEY,
                                CONFIG_TYPE,
                                FIELD_TYPE,
                                MIN_VAL,
                                MAX_VAL,
                                DEF_VAL,
                                VALUE,
                                GUI_TXT,
                                HELP_TXT,
                                MODIFIED_DATE,
                                MODIFIED_USER,
                                DISP_ORDER,
                                GROUP_VAL)
VALUES ('SYS_OBD_PULSE_CFG_FACTOR',
        'N',
        'L',
        '1',
        '2',
        '1',
        '1',
        'Quota factor',
        'Quota factor',
        NULL,
        'admin',
        1,
        '2');

INSERT INTO IVR_CONFIG_MAIN(CONFIG_KEY,
                                CONFIG_TYPE,
                                FIELD_TYPE,
                                MIN_VAL,
                                MAX_VAL,
                                DEF_VAL,
                                VALUE,
                                GUI_TXT,
                                HELP_TXT,
                                MODIFIED_DATE,
                                MODIFIED_USER,
                                DISP_ORDER,
                                GROUP_VAL)
VALUES ('SYS_OBD_SHARED_POOL_OVERLOAD_FACTOR',
        'N',
        'T',
        '0',
        '1000',
        '200',
        '200',
        'OBD Shared Pool Overload Factor',
        'OBD Shared Pool Overload Factor in Percentage',
        NULL,
        'admin',
        4,
        '2');

INSERT INTO IVR_CONFIG_MAIN(CONFIG_KEY,
                                CONFIG_TYPE,
                                FIELD_TYPE,
                                MIN_VAL,
                                MAX_VAL,
                                DEF_VAL,
                                VALUE,
                                GUI_TXT,
                                HELP_TXT,
                                MODIFIED_DATE,
                                MODIFIED_USER,
                                DISP_ORDER,
                                GROUP_VAL)
VALUES ('SYS_OBD_NUM_OF_PARALLER_CAMPS_FOR_EACH_CLIENT',
        'N',
        'T',
        '1',
        '10',
        '1',
        '1',
        'Number of Parallel Active Campaign for each client',
        'Number of Parallel Active Campaign for each client',
        NULL,
        'admin',
        7,
        '2');

INSERT INTO IVR_CONFIG_MAIN(CONFIG_KEY,
                                CONFIG_TYPE,
                                FIELD_TYPE,
                                MIN_VAL,
                                MAX_VAL,
                                DEF_VAL,
                                VALUE,
                                GUI_TXT,
                                HELP_TXT,
                                MODIFIED_DATE,
                                MODIFIED_USER,
                                DISP_ORDER,
                                GROUP_VAL)
VALUES ('SYS_OBD_BARRING_START_HOUR',
        'N',
        'T',
        '0',
        '23',
        '22',
        '22',
        'Barring Start Hour',
        'Barring Start Hour',
        NULL,
        'admin',
        8,
        '2');

INSERT INTO IVR_CONFIG_MAIN(CONFIG_KEY,
                                CONFIG_TYPE,
                                FIELD_TYPE,
                                MIN_VAL,
                                MAX_VAL,
                                DEF_VAL,
                                VALUE,
                                GUI_TXT,
                                HELP_TXT,
                                MODIFIED_DATE,
                                MODIFIED_USER,
                                DISP_ORDER,
                                GROUP_VAL)
VALUES ('SYS_OBD_BARRING_END_HOUR',
        'N',
        'T',
        '0',
        '23',
        '9',
        '9',
        'Barring End Hour',
        'Barring End Hour',
        NULL,
        'admin',
        9,
        '2');

INSERT INTO IVR_CONFIG_MAIN(CONFIG_KEY,
                                CONFIG_TYPE,
                                FIELD_TYPE,
                                MIN_VAL,
                                MAX_VAL,
                                DEF_VAL,
                                VALUE,
                                GUI_TXT,
                                HELP_TXT,
                                MODIFIED_DATE,
                                MODIFIED_USER,
                                DISP_ORDER,
                                GROUP_VAL)
VALUES ('SYS_OBD_CHANNEL_NOT_AVAIL_SCH_TIME',
        'N',
        'T',
        '0',
        '60',
        '1',
        '1',
        'Reschedule time for Channel not available',
        'Reschedule time (in Minutes)',
        NULL,
        'admin',
        0,
        '2');

INSERT INTO IVR_CONFIG_MAIN(CONFIG_KEY,
                                CONFIG_TYPE,
                                FIELD_TYPE,
                                MIN_VAL,
                                MAX_VAL,
                                DEF_VAL,
                                VALUE,
                                GUI_TXT,
                                HELP_TXT,
                                MODIFIED_DATE,
                                MODIFIED_USER,
                                DISP_ORDER,
                                GROUP_VAL)
VALUES ('SYS_OBD_NA_INPRG_POLL_INTERVAL',
        'N',
        'T',
        '0',
        '900',
        '1',
        '2',
        'OBD NonAttempted Inprogress Wait Interval',
        'OBD NonAttempted Inprogress Poll Interval',
        NULL,
        'admin',
        0,
        '2');

COMMIT;

-- -------------------------------------------------------------------
-- IVR_CONFIG_DETAILS                                                -
-- -------------------------------------------------------------------
INSERT INTO IVR_CONFIG_DETAILS(CONFIG_KEY, VALUE, DISPLAY_NAME)
VALUES ('SYS_OBD_CALL_DUR_CONSIDERATION', '1', 'Only Call Duration');

INSERT INTO IVR_CONFIG_DETAILS(CONFIG_KEY, VALUE, DISPLAY_NAME)
VALUES (
          'SYS_OBD_CALL_DUR_CONSIDERATION',
          '2',
          'Setup + Call Duration');

INSERT INTO IVR_CONFIG_DETAILS(CONFIG_KEY, VALUE, DISPLAY_NAME)
VALUES ('SYS_OBD_OVER_LOAD_RESERVED_CHANNEL_POOL', '0', 'Do not Allocate From Reserve Pool');

INSERT INTO IVR_CONFIG_DETAILS(CONFIG_KEY, VALUE, DISPLAY_NAME)
VALUES ('SYS_OBD_OVER_LOAD_RESERVED_CHANNEL_POOL', '1', 'Allocate From Reserve Pool');

INSERT INTO IVR_CONFIG_DETAILS(CONFIG_KEY, VALUE, DISPLAY_NAME)
VALUES ('SYS_OBD_PULSE_CFG_FACTOR', '1', 'Exact Time Consideration');

INSERT INTO IVR_CONFIG_DETAILS(CONFIG_KEY, VALUE, DISPLAY_NAME)
VALUES ('SYS_OBD_PULSE_CFG_FACTOR', '2', 'Round Off Time to Nearest');

-- -------------------------------------------------------------------
-- IVR_EVR_CAUSE_MAST
-- -------------------------------------------------------------------
INSERT INTO IVR_EVR_CAUSE_MAST(EVR_CAUSE, DESCRIPTION, DISPLAY)
VALUES (51, 'OBD SUCCESS', 'OBD Success');

INSERT INTO IVR_EVR_CAUSE_MAST(EVR_CAUSE, DESCRIPTION, DISPLAY)
VALUES (52, 'OBD FAILURE', 'OBD Failure');

COMMIT;

-- --------------------------------------------------------------------------------
-- -- IVR_EVR_EVENT_MAST                                               -
-- --------------------------------------------------------------------------------
INSERT INTO IVR_EVR_EVENT_MAST(EVR_EVENT, DESCRIPTION, DISPLAY)
VALUES (51, 'OBD SCHEDULED', 'OBD Scheduled');

INSERT INTO IVR_EVR_EVENT_MAST(EVR_EVENT, DESCRIPTION, DISPLAY)
VALUES (52, 'OBD DISPATCH', 'OBD Dispatch');

INSERT INTO IVR_EVR_EVENT_MAST(EVR_EVENT, DESCRIPTION, DISPLAY)
VALUES (53, 'OBD RESPONSE', 'OBD Response');

INSERT INTO IVR_EVR_EVENT_MAST(EVR_EVENT, DESCRIPTION, DISPLAY)
VALUES (54, 'OBD DISPATCH RETRY', 'OBD Dispatch Retry');

INSERT INTO IVR_EVR_EVENT_MAST(EVR_EVENT, DESCRIPTION, DISPLAY)
VALUES (55, 'OBD RESPONSE RETRY', 'OBD Response Retry');

COMMIT;

-- --------------------------------------------------------------------------------
-- -- IVR_EVR_REASON_MAST
-- --------------------------------------------------------------------------------
INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (201, 'OBD Scheduled Holiday', 'OBD Scheduled Holiday');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (202, 'OBD Scheduled Expiry', 'OBD Scheduled Expiry');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (203, 'OBD Scheduled DL Active', 'OBD Scheduled DL');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (
          204,
          'OBD Scheduled Invalid Time Zone',
          'OBD Scheduled Invalid Time Zon');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (
          205,
          'OBD Scheduled Invalid Time Frame',
          'OBD Scheduled Invalid Time Fra');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (206, 'OBD Scheduled BL', 'OBD Scheduled BL');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (
          207,
          'OBD Scheduled Campaigns Exceeded',
          'OBD Scheduled Campaigns Exceeded');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (208, 'OBD Scheduler Success', 'OBD Scheduler Success');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (209, 'OBD Rescheduling Success', 'OBD Rescheduling Success');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (210, 'OBD Retry Reschedule Success', 'OBD Retry Reschedule Success');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (221, 'OBD Dispatch Expiry', 'OBD Dispatch Expiry');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (222, 'OBD Dispatch No Quota', 'OBD Dispatch No Quota');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (223, 'OBD Dispatch Throttle', 'OBD Dispatch Throttle');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (224, 'OBD System Error', 'OBD System Error');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (225, 'OBD DB Error', 'OBD DB Error');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (226, 'OBD Dispatcher Success', 'OBD Dispatcher Success');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (227, 'OBD Invalid TPT Client', 'OBD Invalid TPT Client');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (228, 'OBD TPT Success', 'OBD TPT Success');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (
          229,
          'OBD TPT Reserved Pool Overloaded',
          'OBD TPT Reserved Pool Overloaded');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (230, 'OBD TPT No Channel', 'OBD TPT No Channel');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (231, 'OBD TPT Invalid Category', 'OBD TPT Invalid Category');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (232, 'OBD TPT Exceeded', 'OBD TPT Exceeded');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (233, 'OBD TPT No Quota', 'OBD TPT No Quota');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (241, 'OBD Response No Reach', 'No Reachable');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (242, 'OBD Response Switch Off', 'Switch Off');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (243, 'OBD Response No Answer', 'No Answer');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (244, 'OBD Response Busy', 'Busy');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (245, 'OBD Response Reject', 'Reject');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (246, 'OBD Response Fax', 'OBD Response Fax');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (247, 'OBD Response Answer machine', 'OBD Response Answer machine');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (248, 'OBD Response Invalid Number', 'OBD Response  Invalid Number');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (249, 'OBD Response Free Channel', 'OBD Response Free Channel');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (250, 'OBD Response SMS Sent', 'OBD Response SMS Sent');

INSERT INTO IVR_EVR_REASON_MAST(EVR_REASON, DESCRIPTION, DISPLAY)
VALUES (251, 'OBD Response Others', 'OBD Response Others');

COMMIT;

-- --------------------------------------------------------------------------------
-- -- OBD_ALERT_MASTER   
-- --------------------------------------------------------------------------------
INSERT INTO OBD_ALERT_MASTER(EVENT_NO,
                             EVENT_NAME,
                             DESCRIPTION,
                             SUPPORTED_CLIENTS,
                             GUI_DISP_ORDER,
                             STATUS)
VALUES (75,
        'CLNT_QUOTA_NOT_AVAILABLE',
        'Alert when client quota is running short or unavailable',
        0,
        75,
        1);

INSERT INTO OBD_ALERT_MASTER(EVENT_NO,
                             EVENT_NAME,
                             DESCRIPTION,
                             SUPPORTED_CLIENTS,
                             GUI_DISP_ORDER,
                             STATUS)
VALUES (76,
        'CAMP_QUOTA_NOT_AVAILABLE',
        'Alert when campaign quota is running short or unavailable',
        0,
        76,
        1);

INSERT INTO OBD_ALERT_MASTER(EVENT_NO,
                             EVENT_NAME,
                             DESCRIPTION,
                             SUPPORTED_CLIENTS,
                             GUI_DISP_ORDER,
                             STATUS)
VALUES (77,
        'THRESHOLD_REACHED',
        'Alert when client quota has reached the threshold percentage',
        0,
        77,
        1);

INSERT INTO OBD_ALERT_MASTER(EVENT_NO,
                             EVENT_NAME,
                             DESCRIPTION,
                             SUPPORTED_CLIENTS,
                             GUI_DISP_ORDER,
                             STATUS)
VALUES (78,
        'QUOTA_ADDED',
        'Alert when client quota has been added',
        0,
        78,
        1);

INSERT INTO OBD_ALERT_MASTER(EVENT_NO,
                             EVENT_NAME,
                             DESCRIPTION,
                             SUPPORTED_CLIENTS,
                             GUI_DISP_ORDER,
                             STATUS)
VALUES (79,
        'ACCOUNT_EXPIRY',
        'Alert client about expiry',
        0,
        79,
        1);

INSERT INTO OBD_ALERT_MASTER(EVENT_NO,
                             EVENT_NAME,
                             DESCRIPTION,
                             SUPPORTED_CLIENTS,
                             GUI_DISP_ORDER,
                             STATUS)
VALUES (80,
        'ACCOUNT_RENEWAL',
        'Alert client about account renewal',
        0,
        80,
        1);

INSERT INTO OBD_ALERT_MASTER(EVENT_NO,
                             EVENT_NAME,
                             DESCRIPTION,
                             SUPPORTED_CLIENTS,
                             GUI_DISP_ORDER,
                             STATUS)
VALUES (81,
        'ACCOUNT_CREATION',
        'Account creation confirmation alert',
        0,
        81,
        1);

INSERT INTO OBD_ALERT_MASTER(EVENT_NO,
                             EVENT_NAME,
                             DESCRIPTION,
                             SUPPORTED_CLIENTS,
                             GUI_DISP_ORDER,
                             STATUS)
VALUES (82,
        'ACCOUNT_DELETION',
        'Account deletion alert',
        0,
        82,
        1);

INSERT INTO OBD_ALERT_MASTER(EVENT_NO,
                             EVENT_NAME,
                             DESCRIPTION,
                             SUPPORTED_CLIENTS,
                             GUI_DISP_ORDER,
                             STATUS)
VALUES (83,
        'CAMP_STARTED',
        'Alert client at the time of campaign start ',
        0,
        83,
        1);

INSERT INTO OBD_ALERT_MASTER(EVENT_NO,
                             EVENT_NAME,
                             DESCRIPTION,
                             SUPPORTED_CLIENTS,
                             GUI_DISP_ORDER,
                             STATUS)
VALUES (84,
        'CAMP_ON_25_PERCENT',
        'Alert client when campaign completes 25%',
        0,
        84,
        1);

INSERT INTO OBD_ALERT_MASTER(EVENT_NO,
                             EVENT_NAME,
                             DESCRIPTION,
                             SUPPORTED_CLIENTS,
                             GUI_DISP_ORDER,
                             STATUS)
VALUES (85,
        'CAMP_ON_50_PERCENT',
        'Alert client when campaign completes 50%',
        0,
        85,
        1);

INSERT INTO OBD_ALERT_MASTER(EVENT_NO,
                             EVENT_NAME,
                             DESCRIPTION,
                             SUPPORTED_CLIENTS,
                             GUI_DISP_ORDER,
                             STATUS)
VALUES (86,
        'CAMP_ON_75_PERCENT',
        'Alert client when campaign completes 75%',
        0,
        86,
        1);

INSERT INTO OBD_ALERT_MASTER(EVENT_NO,
                             EVENT_NAME,
                             DESCRIPTION,
                             SUPPORTED_CLIENTS,
                             GUI_DISP_ORDER,
                             STATUS)
VALUES (87,
        'CAMP_COMPLETED',
        'Alert client about campaign completion',
        0,
        87,
        1);

INSERT INTO OBD_ALERT_MASTER(EVENT_NO,
                             EVENT_NAME,
                             DESCRIPTION,
                             SUPPORTED_CLIENTS,
                             GUI_DISP_ORDER,
                             STATUS)
VALUES (88,
        'CAMP_STOPPED_FORCE',
        'Alert client when campaign stops',
        0,
        88,
        1);

INSERT INTO OBD_ALERT_MASTER(EVENT_NO,
                             EVENT_NAME,
                             DESCRIPTION,
                             SUPPORTED_CLIENTS,
                             GUI_DISP_ORDER,
                             STATUS)
VALUES (89,
        'CAMP_PAUSED_FORCE',
        'Alert client when campaign paused',
        0,
        89,
        1);

INSERT INTO OBD_ALERT_MASTER(EVENT_NO,
                             EVENT_NAME,
                             DESCRIPTION,
                             SUPPORTED_CLIENTS,
                             GUI_DISP_ORDER,
                             STATUS)
VALUES (90,
        'CAMP_STOPPED_TIMEZONE',
        'Alert client when campaign stops due to timezone',
        0,
        90,
        1);

INSERT INTO OBD_ALERT_MASTER(EVENT_NO,
                             EVENT_NAME,
                             DESCRIPTION,
                             SUPPORTED_CLIENTS,
                             GUI_DISP_ORDER,
                             STATUS)
VALUES (91,
        'CAMP_RESTARTED',
        'Alert client when campaign restarts',
        0,
        91,
        1);

INSERT INTO OBD_ALERT_MASTER(EVENT_NO,
                             EVENT_NAME,
                             DESCRIPTION,
                             SUPPORTED_CLIENTS,
                             GUI_DISP_ORDER,
                             STATUS)
VALUES (92,
        'CAMP_STOPPED_ON_EXPIRY',
        'Alert client when campaign stopped on expiry',
        0,
        92,
        1);

COMMIT;

-- --------------------------------------------------------------------------------
-- -- OBD_CLIENT_MAST   
-- --------------------------------------------------------------------------------
INSERT INTO OBD_CLIENT_MAST(CLIENT_ID,
                            CLIENT_NAME,
                            EMAIL_ID,
                            PHONE_NUM,
                            QUOTA_TYPE,
                            CALL_LIMIT,
                            ALLOCATED_QUOTA,
                            AVAILABLE_QUOTA,
                            ADD_TO_CURRENT_QUOTA,
                            QUOTA_RESET_INTERVAL,
                            CREATION_DATE,
                            ACTIVATION_DATE,
                            EXPIRY_DATE,
                            RENEWAL_FLAG,
                            TIME_ZONE_FLAG,
                            GMT_TIME_ZONE_FLAG,
                            HOLIDAY_FLAG,
                            RETRY_POLICY_FLAG,
                            CLIENT_STATUS,
                            INACTIVE_REASON,
                            PRIORITY,
                            PASSWORD,
                            ALERT_EVENTS,
                            ALERT_MODE,
                            ALERT_FLAG,
                            LIMIT_CONTROL,
                            THRESHOLD_PERCENTAGE,
                            IN_PROGRESS)
VALUES (0,
        'System',
        '0',
        '00000000',
        '0',
        0,
        0,
        0,
        0,
        0,
        SYSDATE(),
        SYSDATE(),
        SYSDATE(),
        0,
        0,
        0,
        0,
        0,
        1,
        0,
        0,
        '0',
        '0',
        0,
        '00000000000000000000',
        0,
        0,
        0);

COMMIT;

UPDATE OBD_CLIENT_MAST SET CLIENT_ID=0 WHERE CLIENT_NAME='System';

COMMIT;

-- --------------------------------------------------------------------------------
-- -- OBD_RETRY_POLICY  
-- --------------------------------------------------------------------------------
INSERT INTO OBD_RETRY_POLICY(RETRY_POLICY_ID,
                             CLIENT_ID,
                             POLICY_NAME,
                             POLICY_DESC,
                             NUM_OF_ATTEMPTS,
                             NO_ANSWER_AT1,
                             NO_ANSWER_AT3,
                             NO_ANSWER_AT4,
                             NO_ANSWER_AT2,
                             NO_ANSWER_AT5,
                             NOT_REACH_AT1,
                             NOT_REACH_AT2,
                             NOT_REACH_AT3,
                             NOT_REACH_AT4,
                             NOT_REACH_AT5,
                             SUBS_BUSY_AT1,
                             SUBS_BUSY_AT2,
                             SUBS_BUSY_AT3,
                             SUBS_BUSY_AT4,
                             SUBS_BUSY_AT5,
                             SWITCH_OFF_AT1,
                             SWITCH_OFF_AT2,
                             SWITCH_OFF_AT3,
                             SWITCH_OFF_AT4,
                             SWITCH_OFF_AT5)
VALUES (0,
        0,
        'Default',
        'Default Retry Policy',
        1,
        1,
        1,
        1,
        1,
        1,
        1,
        1,
        1,
        1,
        1,
        1,
        1,
        1,
        1,
        1,
        1,
        1,
        1,
        1,
        1);
INSERT INTO OBD_RETRY_POLICY(RETRY_POLICY_ID,
                             CLIENT_ID,
                             POLICY_NAME,
                             POLICY_DESC,
                             NUM_OF_ATTEMPTS,
                             NO_ANSWER_AT1,
                             NO_ANSWER_AT3,
                             NO_ANSWER_AT4,
                             NO_ANSWER_AT2,
                             NO_ANSWER_AT5,
                             NOT_REACH_AT1,
                             NOT_REACH_AT2,
                             NOT_REACH_AT3,
                             NOT_REACH_AT4,
                             NOT_REACH_AT5,
                             SUBS_BUSY_AT1,
                             SUBS_BUSY_AT2,
                             SUBS_BUSY_AT3,
                             SUBS_BUSY_AT4,
                             SUBS_BUSY_AT5,
                             SWITCH_OFF_AT1,
                             SWITCH_OFF_AT2,
                             SWITCH_OFF_AT3,
                             SWITCH_OFF_AT4,
                             SWITCH_OFF_AT5)
VALUES (-1,
        0,
        'No Retry',
        'No Retry Policy',
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0,
        0);

UPDATE OBD_RETRY_POLICY SET RETRY_POLICY_ID=0 WHERE POLICY_NAME = 'Default';

COMMIT;



/************************************OBD Installation****************************/


INSERT INTO `GUI_MODULE_MAST`(`MODULE_ID`,`MODULE_NAME`,`FLAG`) values (3,'OBD','');

INSERT INTO `GUI_SUBMODULE_MAST`(`SUBMODULE_ID`,`MODULE_ID`,`SUBMODULE_NAME`,`FLAG`) values (25,3,'OBD_Client',null);
INSERT INTO `GUI_SUBMODULE_MAST`(`SUBMODULE_ID`,`MODULE_ID`,`SUBMODULE_NAME`,`FLAG`) values (26,3,'OBD_Blacklist',null);
INSERT INTO `GUI_SUBMODULE_MAST`(`SUBMODULE_ID`,`MODULE_ID`,`SUBMODULE_NAME`,`FLAG`) values (27,3,'OBD_Campaign',null);
INSERT INTO `GUI_SUBMODULE_MAST`(`SUBMODULE_ID`,`MODULE_ID`,`SUBMODULE_NAME`,`FLAG`) values (28,3,'OBD_Schedule',null);
INSERT INTO `GUI_SUBMODULE_MAST`(`SUBMODULE_ID`,`MODULE_ID`,`SUBMODULE_NAME`,`FLAG`) values (29,3,'OBD_Client_Report',null);
INSERT INTO `GUI_SUBMODULE_MAST`(`SUBMODULE_ID`,`MODULE_ID`,`SUBMODULE_NAME`,`FLAG`) values (30,3,'OBD_Campaign_Report',null);


INSERT INTO `GUI_USER_PERMISSIONS_DET`(`USER_TYPE_ID`,`SUBMODULE_ID`,`WRITE_PERMISSION`) values (1,25,1);
INSERT INTO `GUI_USER_PERMISSIONS_DET`(`USER_TYPE_ID`,`SUBMODULE_ID`,`WRITE_PERMISSION`) values (1,26,1);
INSERT INTO `GUI_USER_PERMISSIONS_DET`(`USER_TYPE_ID`,`SUBMODULE_ID`,`WRITE_PERMISSION`) values (1,27,1);
INSERT INTO `GUI_USER_PERMISSIONS_DET`(`USER_TYPE_ID`,`SUBMODULE_ID`,`WRITE_PERMISSION`) values (1,28,1);
INSERT INTO `GUI_USER_PERMISSIONS_DET`(`USER_TYPE_ID`,`SUBMODULE_ID`,`WRITE_PERMISSION`) values (1,29,1);
INSERT INTO `GUI_USER_PERMISSIONS_DET`(`USER_TYPE_ID`,`SUBMODULE_ID`,`WRITE_PERMISSION`) values (1,30,1);

