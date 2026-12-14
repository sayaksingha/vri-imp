--  @(#) $Id: ObdInsertDefault.sql,v 1.1.4.3 2025/06/12 21:59:48 rithesh Exp $
-- -------------------------------------------------------------------
-- IVR_CONFIG_MAIN -- IVR Config Values                              -
-- -------------------------------------------------------------------
INSERT INTO ivr_config_main
(config_key, config_type, field_type, min_val, max_val, def_val, value, gui_txt, help_txt, modified_date, modified_user, disp_order, group_val)
VALUES('SYS_OBD_MIN_RECORDS_FOR_PERCENTAGE_ALERT', 'S', 'L', '0', '3', '1', '2', 'Call Min Alert  Consideration - SetUp Duration', 'Call Min alert Consideration', '2025-06-28 14:46:19.353', 'Admin', 5, '2');
INSERT INTO ivr_config_main
(config_key, config_type, field_type, min_val, max_val, def_val, value, gui_txt, help_txt, modified_date, modified_user, disp_order, group_val)
VALUES('SYS_OBD_CHANNEL_NOT_AVAIL_SCH_TIME', 'N', 'T', '0', '60', '1', '1', 'Reschedule time for Channel not available', 'Reschedule time (in Minutes)', NULL, 'admin', 0, '2');
INSERT INTO ivr_config_main
(config_key, config_type, field_type, min_val, max_val, def_val, value, gui_txt, help_txt, modified_date, modified_user, disp_order, group_val)
VALUES('KER_RING_DURATION', 'N', 'T', '0', '30', '2', '11', 'Ring Duration Before Call Answered', 'Describes the initial ring duration before answering the call', '2025-08-12 17:53:19.387', 'Admin', 1, '1');
INSERT INTO ivr_config_main
(config_key, config_type, field_type, min_val, max_val, def_val, value, gui_txt, help_txt, modified_date, modified_user, disp_order, group_val)
VALUES('KER_NATIONAL_MSISDN_LENGTH', 'N', 'T', '0', '21', NULL, '10', 'Natioanl MSISDN Length', 'This parameter specify the Length of National MSISDN', '2025-08-12 17:53:19.910', 'Admin', 20, NULL);
INSERT INTO ivr_config_main
(config_key, config_type, field_type, min_val, max_val, def_val, value, gui_txt, help_txt, modified_date, modified_user, disp_order, group_val)
VALUES('KER_ALLOW_INTERNATIONAL_DEST', 'N', 'L', '0', '1', NULL, '1', 'Allow International Destination', 'This parameter specify  whether International destination number allowed or Not', '2025-08-21 10:44:35.713', 'Admin', 21, NULL);
INSERT INTO ivr_config_main
(config_key, config_type, field_type, min_val, max_val, def_val, value, gui_txt, help_txt, modified_date, modified_user, disp_order, group_val)
VALUES('KER_COUNTRY_CODE', 'N', 'T', '0', '9999', NULL, '9605', 'Prefix Country Code', 'This parameter specify  country code , where the platform is deployed', '2025-08-22 05:54:07.386', 'Admin', 19, NULL);
INSERT INTO ivr_config_main
(config_key, config_type, field_type, min_val, max_val, def_val, value, gui_txt, help_txt, modified_date, modified_user, disp_order, group_val)
VALUES('SYS_OBD_BARRING_END_HOUR', 'N', 'T', '0', '23', '9', '9', 'Barring End Hour', 'Barring End Hour', '2025-06-27 15:33:52.264', 'Admin', 9, '2');
INSERT INTO ivr_config_main
(config_key, config_type, field_type, min_val, max_val, def_val, value, gui_txt, help_txt, modified_date, modified_user, disp_order, group_val)
VALUES('SYS_OBD_BARRING_START_HOUR', 'N', 'T', '0', '23', '22', '3', 'Barring Start Hour', 'Barring Start Hour', NULL, 'admin', 8, '2');
INSERT INTO ivr_config_main
(config_key, config_type, field_type, min_val, max_val, def_val, value, gui_txt, help_txt, modified_date, modified_user, disp_order, group_val)
VALUES('SYS_OBD_PERCENTAGE_OF_RESERVED_CHANNELS', 'N', 'T', '0', '100', '40', '100', 'OBD Reserved Channels', 'OBD Reserved Channels in Percentage of Total OBD Channels', NULL, 'admin', 3, '2');
INSERT INTO ivr_config_main
(config_key, config_type, field_type, min_val, max_val, def_val, value, gui_txt, help_txt, modified_date, modified_user, disp_order, group_val)
VALUES('SYS_OBD_SHARED_POOL_OVERLOAD_FACTOR', 'N', 'T', '0', '1000', '200', '300', 'OBD Shared Pool Overload Factor', 'OBD Shared Pool Overload Factor in Percentage', '2025-06-27 11:43:28.948', 'Admin', 4, '2');
INSERT INTO ivr_config_main
(config_key, config_type, field_type, min_val, max_val, def_val, value, gui_txt, help_txt, modified_date, modified_user, disp_order, group_val)
VALUES('SYS_OBD_PULSE_CFG_FACTOR', 'N', 'L', '1', '2', '1', '1', 'Quota factor', 'Quota factor', NULL, 'admin', 1, '2');
INSERT INTO ivr_config_main
(config_key, config_type, field_type, min_val, max_val, def_val, value, gui_txt, help_txt, modified_date, modified_user, disp_order, group_val)
VALUES('SYS_OBD_AGE_FACTOR', 'S', 'T', '0', '4', '0.5', '0.5', 'Aging Factor', 'Aging Factor', NULL, 'admin', 1, '2');
INSERT INTO ivr_config_main
(config_key, config_type, field_type, min_val, max_val, def_val, value, gui_txt, help_txt, modified_date, modified_user, disp_order, group_val)
VALUES('SYS_OBD_AVG_CALL_DUR', 'N', 'T', '10', '1000', '30', '13', 'OBD AVG Call Duration', 'OBD AVG Call Duration', '2025-07-09 12:41:35.558', 'Admin', 1, '2');
INSERT INTO ivr_config_main
(config_key, config_type, field_type, min_val, max_val, def_val, value, gui_txt, help_txt, modified_date, modified_user, disp_order, group_val)
VALUES('SYS_OBD_CALL_DUR_CONSIDERATION', 'S', 'L', '0', '3', '1', '1', 'Call Duration Consideration - SetUp Duration', 'Call Duration Consideration', '2025-06-27 15:03:41.083', 'Admin', 5, '2');
INSERT INTO ivr_config_main
(config_key, config_type, field_type, min_val, max_val, def_val, value, gui_txt, help_txt, modified_date, modified_user, disp_order, group_val)
VALUES('SYS_OBD_CHANNEL_RESET_INTERVAL', 'N', 'T', '1', '86400', '1800', '1800', NULL, NULL, NULL, 'admin', 0, 'Unchecked');
INSERT INTO ivr_config_main
(config_key, config_type, field_type, min_val, max_val, def_val, value, gui_txt, help_txt, modified_date, modified_user, disp_order, group_val)
VALUES('SYS_OBD_OVER_LOAD_RESERVED_CHANNEL_POOL', 'N', 'L', '0', '1', '0', '0', 'Allocate Free Reserved Channels for Pooled Client Types', '(0 - Do not Allocate, 1- Allocate)', NULL, 'admin', 6, '2');
INSERT INTO ivr_config_main
(config_key, config_type, field_type, min_val, max_val, def_val, value, gui_txt, help_txt, modified_date, modified_user, disp_order, group_val)
VALUES('SYS_OBD_NUM_OF_PARALLER_CAMPS_FOR_EACH_CLIENT', 'N', 'T', '1', '10', '1', '1', 'Number of Parallel Active Campaign for each client', 'Number of Parallel Active Campaign for each client', '2025-06-27 15:18:35.837', 'Admin', 7, '2');
INSERT INTO ivr_config_main
(config_key, config_type, field_type, min_val, max_val, def_val, value, gui_txt, help_txt, modified_date, modified_user, disp_order, group_val)
VALUES('SYS_OBD_NUM_OF_CHANNELS', 'N', 'T', '0', '1000', '2', '10', 'OBD Number of Channels', 'OBD Number of Channels as allocated by IVR', NULL, NULL, 0, '2');
INSERT INTO ivr_config_main
(config_key, config_type, field_type, min_val, max_val, def_val, value, gui_txt, help_txt, modified_date, modified_user, disp_order, group_val)
VALUES('SYS_OBD_NA_INPRG_POLL_INTERVAL', 'N', 'T', '0', '900', '1', '2', 'OBD NonAttempted Inprogress Wait Interval', 'OBD NonAttempted Inprogress Poll Interval', NULL, 'admin', 0, '2');
-- -------------------------------------------------------------------
-- IVR_CONFIG_DETAILS                                                -
-- -------------------------------------------------------------------
INSERT INTO ivr_config_details
(config_key, value, display_name)
VALUES('SYS_OBD_CALL_DUR_CONSIDERATION', '1', 'Only Call Duration');
INSERT INTO ivr_config_details
(config_key, value, display_name)
VALUES('SYS_OBD_CALL_DUR_CONSIDERATION', '2', 'Setup + Call Duration');
INSERT INTO ivr_config_details
(config_key, value, display_name)
VALUES('SYS_OBD_OVER_LOAD_RESERVED_CHANNEL_POOL', '0', 'Do not Allocate From Reserve Pool');
INSERT INTO ivr_config_details
(config_key, value, display_name)
VALUES('SYS_OBD_OVER_LOAD_RESERVED_CHANNEL_POOL', '1', 'Allocate From Reserve Pool');
INSERT INTO ivr_config_details
(config_key, value, display_name)
VALUES('SYS_OBD_PULSE_CFG_FACTOR', '1', 'Exact Time Consideration');
INSERT INTO ivr_config_details
(config_key, value, display_name)
VALUES('SYS_OBD_PULSE_CFG_FACTOR', '2', 'Round Off Time to Nearest');
INSERT INTO ivr_config_details
(config_key, value, display_name)
VALUES('KER_ALLOW_INTERNATIONAL_DEST', '0', 'Restrict');
INSERT INTO ivr_config_details
(config_key, value, display_name)
VALUES('KER_ALLOW_INTERNATIONAL_DEST', '1', 'Allow ');
-- -------------------------------------------------------------------
-- IVR_EVR_CAUSE_MAST
-- -------------------------------------------------------------------

INSERT INTO ivr_evr_cause_mast (evr_cause, description, display)
VALUES (51, 'OBD SUCCESS', 'OBD Success');

INSERT INTO ivr_evr_cause_mast (evr_cause, description, display)
VALUES (52, 'OBD FAILURE', 'OBD Failure');

-- --------------------------------------------------------------------------------
-- -- IVR_EVR_EVENT_MAST                                               -
-- --------------------------------------------------------------------------------
INSERT INTO ivr_evr_event_mast (evr_event, description, display)
VALUES (51, 'OBD SCHEDULED', 'OBD Scheduled');

INSERT INTO ivr_evr_event_mast (evr_event, description, display)
VALUES (52, 'OBD DISPATCH', 'OBD Dispatch');

INSERT INTO ivr_evr_event_mast (evr_event, description, display)
VALUES (53, 'OBD RESPONSE', 'OBD Response');

INSERT INTO ivr_evr_event_mast (evr_event, description, display)
VALUES (54, 'OBD DISPATCH RETRY', 'OBD Dispatch Retry');

INSERT INTO ivr_evr_event_mast (evr_event, description, display)
VALUES (55, 'OBD RESPONSE RETRY', 'OBD Response Retry');



--
--INSERT INTO ivr_config_main
--(config_key, config_type, field_type, min_val, max_val, def_val, value, gui_txt, help_txt, modified_date, modified_user, disp_order, group_val)
--VALUES('SYS_SCHEDULE_RETRY_TIME', 'N', 'T', '1', '60', '30', '36', 'Schedule Retry Interval', 'Describes the Schedule Retry interval(in Seconds)', '2025-06-11 15:09:08.093', 'Admin', 1, '1');

--INSERT INTO ivr_config_main
--(config_key, config_type, field_type, min_val, max_val, def_val, value, gui_txt, help_txt, modified_date, modified_user, disp_order, group_val)
--VALUES('SYS_SCHEDULE_RETRY_ATTEMPTS', 'N', 'T', '1', '5', '3', '4', 'Schedule Retry Attempts', 'Describes the Schedule Retry attempts count', '2025-06-11 15:10:22.117', 'Admin', 1, '1');


--INSERT INTO ivr_config_main
--(config_key, config_type, field_type, min_val, max_val, def_val, value, gui_txt, help_txt, modified_date, modified_user, disp_order, group_val)
--VALUES('SYS_CHARGING_FUNCTION_TYPE', 'N', 'L', '0', '2', '0', '2', 'Charging Function Type', 'Describes the System charging Information (0-None, 1-Duration, 2-Content)', '2025-06-27 10:41:41.598', 'Admin', 1, '1');

-- --------------------------------------------------------------------------------
-- -- IVR_EVR_REASON_MAST
-- --------------------------------------------------------------------------------
INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (201, 'OBD Scheduled Holiday', 'OBD Scheduled Holiday');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (202, 'OBD Scheduled Expiry', 'OBD Scheduled Expiry');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (203, 'OBD Scheduled DL Active', 'OBD Scheduled DL');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (204, 'OBD Scheduled Invalid Time Zone', 'OBD Scheduled Invalid Time Zon');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (205, 'OBD Scheduled Invalid Time Frame', 'OBD Scheduled Invalid Time Fra');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (206, 'OBD Scheduled BL', 'OBD Scheduled BL');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (207, 'OBD Scheduled Campaigns Exceeded', 'OBD Scheduled Campaigns Exceeded');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (208, 'OBD Scheduler Success', 'OBD Scheduler Success');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (209, 'OBD Rescheduling Success', 'OBD Rescheduling Success');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (210, 'OBD Retry Reschedule Success', 'OBD Retry Reschedule Success');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (221, 'OBD Dispatch Expiry', 'OBD Dispatch Expiry');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (222, 'OBD Dispatch No Quota', 'OBD Dispatch No Quota');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (223, 'OBD Dispatch Throttle', 'OBD Dispatch Throttle');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (224, 'OBD System Error', 'OBD System Error');
INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (225, 'OBD DB Error', 'OBD DB Error');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (226, 'OBD Dispatcher Success', 'OBD Dispatcher Success');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (227, 'OBD Invalid TPT Client', 'OBD Invalid TPT Client');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (228, 'OBD TPT Success', 'OBD TPT Success');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (229, 'OBD TPT Reserved Pool Overloaded', 'OBD TPT Reserved Pool Overloaded');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (230, 'OBD TPT No Channel', 'OBD TPT No Channel');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (231, 'OBD TPT Invalid Category', 'OBD TPT Invalid Category');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (232, 'OBD TPT Exceeded', 'OBD TPT Exceeded');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (233, 'OBD TPT No Quota', 'OBD TPT No Quota');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (241, 'OBD Response No Reach', 'No Reachable');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (242, 'OBD Response Switch Off', 'Switch Off');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (243, 'OBD Response No Answer', 'No Answer');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (244, 'OBD Response Busy', 'Busy');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (245, 'OBD Response Reject', 'Reject');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (246, 'OBD Response Fax', 'OBD Response Fax');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (247, 'OBD Response Answer machine', 'OBD Response Answer machine');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (248, 'OBD Response Invalid Number', 'OBD Response  Invalid Number');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (249, 'OBD Response Free Channel', 'OBD Response Free Channel');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (250, 'OBD Response SMS Sent', 'OBD Response SMS Sent');

INSERT INTO ivr_evr_reason_mast (evr_reason, description, display)
VALUES (251, 'OBD Response Others', 'OBD Response Others');

-- --------------------------------------------------------------------------------
-- -- OBD_ALERT_MASTER
-- --------------------------------------------------------------------------------
-- --------------------------------------------------------------------------------
-- -- OBD_ALERT_MASTER
-- --------------------------------------------------------------------------------
INSERT INTO alert_master (event_no,
                              event_name,
                              description,
                              supported_clients,
                              gui_disp_order,
                              status)
VALUES (75,
        'CLNT_QUOTA_NOT_AVAILABLE',
        'Alert when client quota is running short or unavailable',
        0,
        75,
        1);

INSERT INTO alert_master (event_no,
                              event_name,
                              description,
                              supported_clients,
                              gui_disp_order,
                              status)
VALUES (76,
        'CAMP_QUOTA_NOT_AVAILABLE',
        'Alert when campaign quota is running short or unavailable',
        0,
        76,
        1);

INSERT INTO alert_master (event_no,
                              event_name,
                              description,
                              supported_clients,
                              gui_disp_order,
                              status)
VALUES (77,
        'THRESHOLD_REACHED',
        'Alert when client quota has reached the threshold percentage',
        0,
        77,
        1);

INSERT INTO alert_master (event_no,
                              event_name,
                              description,
                              supported_clients,
                              gui_disp_order,
                              status)
VALUES (78,
        'QUOTA_ADDED',
        'Alert when client quota has been added',
        0,
        78,
        1);

INSERT INTO alert_master (event_no,
                              event_name,
                              description,
                              supported_clients,
                              gui_disp_order,
                              status)
VALUES (79,
        'ACCOUNT_EXPIRY',
        'Alert client about expiry',
        0,
        79,
        1);

INSERT INTO alert_master (event_no,
                              event_name,
                              description,
                              supported_clients,
                              gui_disp_order,
                              status)
VALUES (80,
        'ACCOUNT_RENEWAL',
        'Alert client about account renewal',
        0,
        80,
        1);

INSERT INTO alert_master (event_no,
                              event_name,
                              description,
                              supported_clients,
                              gui_disp_order,
                              status)
VALUES (81,
        'ACCOUNT_CREATION',
        'Account creation confirmation alert',
        0,
        81,
        1);

INSERT INTO alert_master (event_no,
                              event_name,
                              description,
                              supported_clients,
                              gui_disp_order,
                              status)
VALUES (82,
        'ACCOUNT_DELETION',
        'Account deletion alert',
        0,
        82,
        1);

INSERT INTO alert_master (event_no,
                              event_name,
                              description,
                              supported_clients,
                              gui_disp_order,
                              status)
VALUES (83,
        'CAMP_STARTED',
        'Alert client at the time of campaign start ',
        0,
        83,
        1);

INSERT INTO alert_master (event_no,
                              event_name,
                              description,
                              supported_clients,
                              gui_disp_order,
                              status)
VALUES (84,
        'CAMP_ON_25_PERCENT',
        'Alert client when campaign completes 25%',
        0,
        84,
        1);

INSERT INTO alert_master (event_no,
                              event_name,
                              description,
                              supported_clients,
                              gui_disp_order,
                              status)
VALUES (85,
        'CAMP_ON_50_PERCENT',
        'Alert client when campaign completes 50%',
        0,
        85,
        1);

INSERT INTO alert_master (event_no,
                              event_name,
                              description,
                              supported_clients,
                              gui_disp_order,
                              status)
VALUES (86,
        'CAMP_ON_75_PERCENT',
        'Alert client when campaign completes 75%',
        0,
        86,
        1);

INSERT INTO alert_master (event_no,
                              event_name,
                              description,
                              supported_clients,
                              gui_disp_order,
                              status)
VALUES (87,
        'CAMP_COMPLETED',
        'Alert client about campaign completion',
        0,
        87,
        1);

INSERT INTO alert_master (event_no,
                              event_name,
                              description,
                              supported_clients,
                              gui_disp_order,
                              status)
VALUES (88,
        'CAMP_STOPPED_FORCE',
        'Alert client when campaign stops',
        0,
        88,
        1);

INSERT INTO alert_master (event_no,
                              event_name,
                              description,
                              supported_clients,
                              gui_disp_order,
                              status)
VALUES (89,
        'CAMP_PAUSED_FORCE',
        'Alert client when campaign paused',
        0,
        89,
        1);

INSERT INTO alert_master (event_no,
                              event_name,
                              description,
                              supported_clients,
                              gui_disp_order,
                              status)
VALUES (90,
        'CAMP_STOPPED_TIMEZONE',
        'Alert client when campaign stops due to timezone',
        0,
        90,
        1);

INSERT INTO alert_master (event_no,
                              event_name,
                              description,
                              supported_clients,
                              gui_disp_order,
                              status)
VALUES (91,
        'CAMP_RESTARTED',
        'Alert client when campaign restarts',
        0,
        91,
        1);

INSERT INTO alert_master (event_no,
                              event_name,
                              description,
                              supported_clients,
                              gui_disp_order,
                              status)
VALUES (92,
        'CAMP_STOPPED_ON_EXPIRY',
        'Alert client when campaign stopped on expiry',
        0,
        92,
        1);


-- --------------------------------------------------------------------------------
-- -- OBD_CLIENT_MAST
-- --------------------------------------------------------------------------------
INSERT INTO obd_client_mast(client_id,
                            client_name,
                            email_id,
                            phone_num,
                            quota_type,
                            call_limit,
                            allocated_quota,
                            available_quota,
                            add_to_current_quota,
                            quota_reset_interval,
                            creation_date,
                            activation_date,
                            expiry_date,
                            renewal_flag,
                            time_zone_flag,
                            gmt_time_zone_flag,
                            holiday_flag,
                            retry_policy_flag,
                            client_status,
                            inactive_reason,
                            priority,
                            password,
                            alert_events,
                            alert_mode,
                            alert_flag,
                            limit_control,
                            threshold_percentage,
                            in_progress)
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
        CURRENT_TIMESTAMP,
        CURRENT_TIMESTAMP,
        CURRENT_TIMESTAMP,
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

UPDATE obd_client_mast SET client_id = 0 WHERE client_name = 'System';


-- --------------------------------------------------------------------------------
-- OBD_RETRY_POLICY
-- --------------------------------------------------------------------------------
INSERT INTO obd_retry_policy(retry_policy_id,
                             client_id,
                             policy_name,
                             policy_desc,
                             num_of_attempts,
                             no_answer_at1,
                             no_answer_at3,
                             no_answer_at4,
                             no_answer_at2,
                             no_answer_at5,
                             not_reach_at1,
                             not_reach_at2,
                             not_reach_at3,
                             not_reach_at4,
                             not_reach_at5,
                             subs_busy_at1,
                             subs_busy_at2,
                             subs_busy_at3,
                             subs_busy_at4,
                             subs_busy_at5,
                             switch_off_at1,
                             switch_off_at2,
                             switch_off_at3,
                             switch_off_at4,
                             switch_off_at5)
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

INSERT INTO obd_retry_policy(retry_policy_id,
                             client_id,
                             policy_name,
                             policy_desc,
                             num_of_attempts,
                             no_answer_at1,
                             no_answer_at3,
                             no_answer_at4,
                             no_answer_at2,
                             no_answer_at5,
                             not_reach_at1,
                             not_reach_at2,
                             not_reach_at3,
                             not_reach_at4,
                             not_reach_at5,
                             subs_busy_at1,
                             subs_busy_at2,
                             subs_busy_at3,
                             subs_busy_at4,
                             subs_busy_at5,
                             switch_off_at1,
                             switch_off_at2,
                             switch_off_at3,
                             switch_off_at4,
                             switch_off_at5)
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

UPDATE obd_retry_policy SET retry_policy_id = 0 WHERE policy_name = 'Default';


-- --------------------------------------------------------------------------------
-- GUI MODULE AND PERMISSIONS
-- --------------------------------------------------------------------------------
INSERT INTO gui_module_mast(module_id, module_name, flag)
VALUES (3, 'OBD', '');

INSERT INTO gui_submodule_mast(submodule_id, module_id, submodule_name, flag)
VALUES (25, 3, 'OBD_Client', NULL);
INSERT INTO gui_submodule_mast(submodule_id, module_id, submodule_name, flag)
VALUES (26, 3, 'OBD_Blacklist', NULL);
INSERT INTO gui_submodule_mast(submodule_id, module_id, submodule_name, flag)
VALUES (27, 3, 'OBD_Campaign', NULL);
INSERT INTO gui_submodule_mast(submodule_id, module_id, submodule_name, flag)
VALUES (28, 3, 'OBD_Schedule', NULL);
INSERT INTO gui_submodule_mast(submodule_id, module_id, submodule_name, flag)
VALUES (29, 3, 'OBD_Client_Report', NULL);
INSERT INTO gui_submodule_mast(submodule_id, module_id, submodule_name, flag)
VALUES (30, 3, 'OBD_Campaign_Report', NULL);

INSERT INTO gui_user_permissions_det(user_type_id, submodule_id, write_permission)
VALUES (1, 25, 1);
INSERT INTO gui_user_permissions_det(user_type_id, submodule_id, write_permission)
VALUES (1, 26, 1);
INSERT INTO gui_user_permissions_det(user_type_id, submodule_id, write_permission)
VALUES (1, 27, 1);
INSERT INTO gui_user_permissions_det(user_type_id, submodule_id, write_permission)
VALUES (1, 28, 1);
INSERT INTO gui_user_permissions_det(user_type_id, submodule_id, write_permission)
VALUES (1, 29, 1);
INSERT INTO gui_user_permissions_det(user_type_id, submodule_id, write_permission)
VALUES (1, 30, 1);



INSERT INTO ivr_lang_mast (lang_id, lang, status, lang_dir, lang_sort_order)
VALUES (0, 'Unicode English', 1, 'english', 0);

INSERT INTO ivr_lang_mast (lang_id, lang, status, lang_dir, lang_sort_order)
VALUES (1, 'English', 1, 'english', 1);

INSERT INTO ivr_lang_mast (lang_id, lang, status, lang_dir, lang_sort_order)
VALUES (2, 'Creole', 0, 'creole', 0);

INSERT INTO ivr_lang_mast (lang_id, lang, status, lang_dir, lang_sort_order)
VALUES (3, 'Divehi', 1, 'divehi', 0);



INSERT INTO speak_format_display(type, format, display_order) VALUES ('Text_String','Null',1);
INSERT INTO speak_format_display(type, format, display_order) VALUES ('Number','In Digit',2);
INSERT INTO speak_format_display(type, format, display_order) VALUES ('Number','In Numbers',3);
INSERT INTO speak_format_display(type, format, display_order) VALUES ('Number','In Digit With Fraction',4);
INSERT INTO speak_format_display(type, format, display_order) VALUES ('Number','In Numbers With Fraction',5);
INSERT INTO speak_format_display(type, format, display_order) VALUES ('Currency','In Dollar',7);
INSERT INTO speak_format_display(type, format, display_order) VALUES ('Currency','In Dinar',8);
INSERT INTO speak_format_display(type, format, display_order) VALUES ('Currency','In Rupee',9);
INSERT INTO speak_format_display(type, format, display_order) VALUES ('Date','DD/MM/YYYY',10);
INSERT INTO speak_format_display(type, format, display_order) VALUES ('Date','MM/DD/YYYY',11);
INSERT INTO speak_format_display(type, format, display_order) VALUES ('Date','DD/MON/YYYY',12);
INSERT INTO speak_format_display(type, format, display_order) VALUES ('Date','MON/DD/YYYY',13);
INSERT INTO speak_format_display(type, format, display_order) VALUES ('Time','HH:MI',17);
INSERT INTO speak_format_display(type, format, display_order) VALUES ('Time','HH24:MI',16);
INSERT INTO speak_format_display(type, format, display_order) VALUES ('Time','HH:MI:SS',15);
INSERT INTO speak_format_display(type, format, display_order) VALUES ('Time','HH24:MI:SS',14);
INSERT INTO speak_format_display(type, format, display_order) VALUES ('Date_And_Time','DD/MM/YYYY HH24:MI:SS',18);
INSERT INTO speak_format_display(type, format, display_order) VALUES ('Date_And_Time','DD/MM/YYYY HH:MI:SS',19);
INSERT INTO speak_format_display(type, format, display_order) VALUES ('Date_And_Time','DD/MON/YYYY HH:MI:SS',20);
INSERT INTO speak_format_display(type, format, display_order) VALUES ('Date_And_Time','DD/MON/YYYY HH24:MI:SS',21);
INSERT INTO speak_format_display(type, format, display_order) VALUES ('Date_And_Time','MM/DD/YYYY HH24:MI:SS',22);
INSERT INTO speak_format_display(type, format, display_order) VALUES ('Date_And_Time','MM/DD/YYYY HH:MI:SS',23);
INSERT INTO speak_format_display(type, format, display_order) VALUES ('Date_And_Time','MON/DD/YYYY HH:MI:SS',24);
INSERT INTO speak_format_display(type, format, display_order) VALUES ('Date_And_Time','MON/DD/YYYY HH24:MI:SS',25);

DELETE FROM speak_format_display WHERE type = 'Text_String';

INSERT INTO alert_sms_details
(event_no, sms_dcs, sms_oa, sms_ot, sms_np, sms_msg, alert_super, alert_admin)
VALUES(75, 0, '123456', 2, 1, decode('44656172205F5F24315F5F2C20796F757220617661696C61626C652071756F7461205F5F24325F5F206861732065787069726564206F6E205F5F24335F5F2E','hex'), 0, 0);
INSERT INTO alert_sms_details
(event_no, sms_dcs, sms_oa, sms_ot, sms_np, sms_msg, alert_super, alert_admin)
VALUES(76, 0, '123456', 2, 1, decode('44656172205F5F24315F5F2C20796F757220616C6C6F63617465642071756F7461206973205F5F24325F5F2C20617661696C61626C652071756F7461206973205F5F24335F5F2E20466F722043616D70205F5F24345F5F20616C6C6F63617465642071756F7461206973205F5F24355F5F20616E642063616D7020656E646564206F6E205F5F24365F5F2E','hex'), 0, 0);
INSERT INTO alert_sms_details
(event_no, sms_dcs, sms_oa, sms_ot, sms_np, sms_msg, alert_super, alert_admin)
VALUES(77, 0, '123456', 2, 1, decode('44656172205F5F24315F5F2C20796F75722071756F7461206861732072656163686564207468726573686F6C64206F66205F5F24345F5F2E20416C6C6F63617465642071756F7461206973205F5F24325F5F20616E6420617661696C61626C652071756F7461206973205F5F24335F5F2E20','hex'), 0, 0);
INSERT INTO alert_sms_details
(event_no, sms_dcs, sms_oa, sms_ot, sms_np, sms_msg, alert_super, alert_admin)
VALUES(78, 0, '123456', 2, 1, decode('44656172205F5F24315F5F2C2071756F7461205F5F24345F5F20697320616464656420746F20796F7572206163636F756E742E20416C6C6F63617465642071756F7461206973205F5F24325F5F20616E6420617661696C61626C652071756F7461206973205F5F24335F5F2E','hex'), 0, 0);
INSERT INTO alert_sms_details
(event_no, sms_dcs, sms_oa, sms_ot, sms_np, sms_msg, alert_super, alert_admin)
VALUES(79, 0, '123456', 2, 1, decode('44656172205F5F24315F5F2C20796F7572204163636F756E742065787069726564206F6E205F5F24325F5F2E','hex'), 0, 0);
INSERT INTO alert_sms_details
(event_no, sms_dcs, sms_oa, sms_ot, sms_np, sms_msg, alert_super, alert_admin)
VALUES(80, 0, '123456', 2, 1, decode('44656172205F5F24315F5F2C20796F7572204163636F756E742065787069726564206F6E205F5F24325F5F2E','hex'), 0, 0);
INSERT INTO alert_sms_details
(event_no, sms_dcs, sms_oa, sms_ot, sms_np, sms_msg, alert_super, alert_admin)
VALUES(81, 0, '123456', 2, 1, decode('44656172205F5F24315F5F2C20796F7572206163636F756E742063726561746564206F6E205F5F24325F5F2C20616374697661746573206F6E205F5F24335F5F2C2056616C6964697479205F5F24345F5F2E','hex'), 0, 0);
INSERT INTO alert_sms_details
(event_no, sms_dcs, sms_oa, sms_ot, sms_np, sms_msg, alert_super, alert_admin)
VALUES(82, 0, '123456', 2, 1, decode('44656172205F5F24315F5F2C20796F7572206163636F756E742063726561746564206F6E205F5F24325F5F2C20616374697661746564206F6E205F5F24335F5F20616E642065787069726564206F6E205F5F24345F5F20686173206265656E2064656C657465642E','hex'), 0, 0);
INSERT INTO alert_sms_details
(event_no, sms_dcs, sms_oa, sms_ot, sms_np, sms_msg, alert_super, alert_admin)
VALUES(83, 0, '123456', 2, 1, decode('44656172205F5F24315F5F2C20796F75722063616D70205F5F24325F5F206861732073746172746564206174205F5F24335F5F2077696C6C20626520656E64206F6E205F5F24345F5F2E20546F74616C2063616C6C7320666F72207468652063616D70206973205F5F24355F5F2E','hex'), 0, 0);
INSERT INTO alert_sms_details
(event_no, sms_dcs, sms_oa, sms_ot, sms_np, sms_msg, alert_super, alert_admin)
VALUES(84, 0, '123456', 2, 1, decode('44656172205F5F24315F5F2C20796F75722063616D70205F5F24325F5F206861732032352520636F6D706C657465642E20546F74616C2063616C6C73205F5F24335F5F2C20436F6D706C657465642063616C6C73205F5F24345F5F204661696C65642063616C6C73205F5F24355F5F2E','hex'), 0, 0);
INSERT INTO alert_sms_details
(event_no, sms_dcs, sms_oa, sms_ot, sms_np, sms_msg, alert_super, alert_admin)
VALUES(85, 0, '123456', 2, 1, decode('44656172205F5F24315F5F2C20796F75722063616D70205F5F24325F5F206861732035302520636F6D706C657465642E20546F74616C2063616C6C73205F5F24335F5F2C20436F6D706C657465642063616C6C73205F5F24345F5F204661696C65642063616C6C73205F5F24355F5F2E','hex'), 0, 0);
INSERT INTO alert_sms_details
(event_no, sms_dcs, sms_oa, sms_ot, sms_np, sms_msg, alert_super, alert_admin)
VALUES(86, 0, '123456', 2, 1, decode('44656172205F5F24315F5F2C20796F75722063616D70205F5F24325F5F206861732037352520636F6D706C657465642E20546F74616C2063616C6C73205F5F24335F5F2C20436F6D706C657465642063616C6C73205F5F24345F5F204661696C65642063616C6C73205F5F24355F5F2E','hex'), 0, 0);
INSERT INTO alert_sms_details
(event_no, sms_dcs, sms_oa, sms_ot, sms_np, sms_msg, alert_super, alert_admin)
VALUES(87, 0, '123456', 2, 1, decode('44656172205F5F24315F5F2C20796F75722063616D70205F5F24325F5F2068617320636F6D706C657465642E2053746172746564206F6E205F5F24335F5F2C2056616C696420757020746F205F5F24345F5F2E2020546F74616C2063616C6C73205F5F24355F5F2C20436F6D706C657465642063616C6C73205F5F24365F5F204661696C65642063616C6C73205F5F24375F5F2E','hex'), 0, 0);
INSERT INTO alert_sms_details
(event_no, sms_dcs, sms_oa, sms_ot, sms_np, sms_msg, alert_super, alert_admin)
VALUES(88, 0, '123456', 2, 1, decode('44656172205F5F24315F5F2C20796F75722063616D70205F5F24325F5F206861732073746F7070656420666F72636566756C6C79206174205F5F24345F5F2C2073746172746564206F6E205F5F24335F5F2E2020546F74616C2063616C6C73205F5F24355F5F2C20436F6D706C657465642063616C6C73205F5F24365F5F204661696C65642063616C6C73205F5F24375F5F2E','hex'), 0, 0);
INSERT INTO alert_sms_details
(event_no, sms_dcs, sms_oa, sms_ot, sms_np, sms_msg, alert_super, alert_admin)
VALUES(89, 0, '123456', 2, 1, decode('44656172205F5F24315F5F2C20796F75722063616D70205F5F24325F5F206861732070617573656420666F72636566756C6C79206174205F5F24345F5F2C2073746172746564206F6E205F5F24335F5F2E2020546F74616C2063616C6C73205F5F24355F5F2C20436F6D706C657465642063616C6C73205F5F24365F5F204661696C65642063616C6C73205F5F24375F5F2E','hex'), 0, 0);
INSERT INTO alert_sms_details
(event_no, sms_dcs, sms_oa, sms_ot, sms_np, sms_msg, alert_super, alert_admin)
VALUES(90, 0, '123456', 2, 1, decode('44656172205F5F24315F5F2C20796F75722063616D70205F5F24325F5F20686173207363686564756C656420746F205F5F24335F5F2C2076616C6964697479205F5F24345F5F2C2064756520746F2074696D657A6F6E652E','hex'), 0, 0);
INSERT INTO alert_sms_details
(event_no, sms_dcs, sms_oa, sms_ot, sms_np, sms_msg, alert_super, alert_admin)
VALUES(91, 0, '123456', 2, 1, decode('44656172205F5F24315F5F2C20796F75722063616D70205F5F24325F5F2068617320726573746172746564206F6E205F5F24335F5F2E20546F74616C2063616C6C73205F5F24345F5F2C20436F6D706C657465642063616C6C73205F5F24355F5F2C204661696C65642063616C6C73205F5F24365F5F2E','hex'), 0, 0);
INSERT INTO alert_sms_details
(event_no, sms_dcs, sms_oa, sms_ot, sms_np, sms_msg, alert_super, alert_admin)
VALUES(92, 0, '123456', 2, 1, decode('44656172205F5F24315F5F2C20796F75722063616D70205F5F24325F5F206861732073746F707065642064756520746F20796F7572206163636F756E74206578706972792E2043616D702073746172746564206F6E205F5F24335F5F2C2056616C6964697479205F5F24345F5F2E20546F74616C2063616C6C73205F5F24355F5F2C20436F6D706C657465642063616C6C73205F5F24365F5F2C204661696C65642043616C6C73205F5F24375F5F2E','hex'), 0, 0);


INSERT INTO obd_tts_voice_model
(model_name, model_value, model_id)
VALUES('Eleven v3 (alpha)', 'eleven_v3', 1);
INSERT INTO obd_tts_voice_model
(model_name, model_value, model_id)
VALUES('Eleven Multilingual v2', 'eleven_multilingual_v2', 2);
INSERT INTO obd_tts_voice_model
(model_name, model_value, model_id)
VALUES('Eleven Flash v2.5', 'eleven_flash_v2_5', 3);
INSERT INTO obd_tts_voice_model
(model_name, model_value, model_id)
VALUES('Eleven Turbo v2.5', 'eleven_turbo_v2_5', 4);
INSERT INTO obd_tts_voice_model
(model_name, model_value, model_id)
VALUES('Default', 'default', 0);


INSERT INTO voice_type_mast
(voice_type_id, voice_type_name, voice_value)
VALUES(1, 'James - Husky & Engaging', 'EkK5I93UQWFDigLMpZcX');
INSERT INTO voice_type_mast
(voice_type_id, voice_type_name, voice_value)
VALUES(2, 'Juniper', 'aMSt68OGf4xUZAnLpTU8');
INSERT INTO voice_type_mast
(voice_type_id, voice_type_name, voice_value)
VALUES(3, 'Arabella', 'Z3R5wn05IrDiVCyEkUrK');
INSERT INTO voice_type_mast
(voice_type_id, voice_type_name, voice_value)
VALUES(4, 'Alice', 'Xb7hH8MSUJpSbSDYk0k2');
INSERT INTO voice_type_mast
(voice_type_id, voice_type_name, voice_value)
VALUES(5, 'Bill', 'pqHfZKP75CvOlQylNhV4');
INSERT INTO voice_type_mast
(voice_type_id, voice_type_name, voice_value)
VALUES(6, 'Brian', 'nPczCjzI2devNBz1zQrb');
INSERT INTO voice_type_mast
(voice_type_id, voice_type_name, voice_value)
VALUES(7, 'Callum', 'N2lVS1w4EtoT3dr4eOWO');
INSERT INTO voice_type_mast
(voice_type_id, voice_type_name, voice_value)
VALUES(8, 'Charlie ', 'IKne3meq5aSn9XLyUdCD');
INSERT INTO voice_type_mast
(voice_type_id, voice_type_name, voice_value)
VALUES(9, 'Niraj - Hindi Narrator', 'zgqefOY5FPQ3bB7OZTVR');
INSERT INTO voice_type_mast
(voice_type_id, voice_type_name, voice_value)
VALUES(10, 'Devi ', 'MF4J4IDTRo0AxOO4dpFR');
INSERT INTO voice_type_mast
(voice_type_id, voice_type_name, voice_value)
VALUES(0, 'Default', 'default');



INSERT INTO obd_model_voice_map
(model_id, voice_type_id)
VALUES(1, 1);
INSERT INTO obd_model_voice_map
(model_id, voice_type_id)
VALUES(1, 2);
INSERT INTO obd_model_voice_map
(model_id, voice_type_id)
VALUES(1, 3);
INSERT INTO obd_model_voice_map
(model_id, voice_type_id)
VALUES(2, 4);
INSERT INTO obd_model_voice_map
(model_id, voice_type_id)
VALUES(2, 5);
INSERT INTO obd_model_voice_map
(model_id, voice_type_id)
VALUES(2, 6);
INSERT INTO obd_model_voice_map
(model_id, voice_type_id)
VALUES(3, 7);
INSERT INTO obd_model_voice_map
(model_id, voice_type_id)
VALUES(3, 8);
INSERT INTO obd_model_voice_map
(model_id, voice_type_id)
VALUES(4, 9);
INSERT INTO obd_model_voice_map
(model_id, voice_type_id)
VALUES(4, 10);
INSERT INTO obd_model_voice_map
(model_id, voice_type_id)
VALUES(0, 0);



