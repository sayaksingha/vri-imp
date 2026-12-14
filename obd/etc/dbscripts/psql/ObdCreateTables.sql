/*==============================================================*/
/* Table: IVR_CONFIG_MAIN                                       */
/*==============================================================*/

CREATE TABLE ivr_config_main (
	config_key varchar(50) NOT NULL,
	config_type bpchar(1) NULL,
	field_type bpchar(1) NULL,
	min_val varchar(15) NULL,
	max_val varchar(15) NULL,
	def_val varchar(200) NULL,
	value varchar(200) NULL,
	gui_txt varchar(200) NULL,
	help_txt varchar(500) NULL,
	modified_date timestamp NULL,
	modified_user varchar(20) NULL,
	disp_order int8 NULL,
	group_val varchar(20) NULL,
	CONSTRAINT ivr_config_main_pkey PRIMARY KEY (config_key)
);

/*==============================================================*/
/* Table: IVR_CONFIG_DETAILS                                    */
/*==============================================================*/

CREATE TABLE ivr_config_details (
	config_key varchar(50) NULL,
	value varchar(50) NULL,
	display_name varchar(50) NULL,
	CONSTRAINT fk_config_key FOREIGN KEY (config_key) REFERENCES ivr_config_main(config_key) ON DELETE RESTRICT ON UPDATE RESTRICT
);
CREATE INDEX ivr_config_details_config_key ON ivr_config_details USING btree (config_key);

/*==============================================================*/
/* Table: IVR_EVR_CAUSE_MAST                                    */
/*==============================================================*/
CREATE TABLE ivr_evr_cause_mast (
	evr_cause int4 NOT NULL,
	description varchar(40) NOT NULL,
	display varchar(30) NOT NULL,
	CONSTRAINT ivr_evr_cause_mast_pkey PRIMARY KEY (evr_cause)
);

/*==============================================================*/
/* Table: IVR_EVR_EVENT_MAST                                    */
/*==============================================================*/

CREATE TABLE ivr_evr_event_mast (
	evr_event int4 NOT NULL,
	description varchar(40) NOT NULL,
	display varchar(30) NOT NULL,
	CONSTRAINT ivr_evr_event_mast_pkey PRIMARY KEY (evr_event)
);

/*==============================================================*/
/* Table: IVR_EVR_REASON_MAST                                   */
/*==============================================================*/

CREATE TABLE ivr_evr_reason_mast (
	evr_reason int4 NOT NULL,
	description varchar(40) NOT NULL,
	display varchar(40) NOT NULL,
	CONSTRAINT ivr_evr_reason_mast_pkey PRIMARY KEY (evr_reason)
);

-- Table: gui_module_mast

CREATE TABLE gui_module_mast (
	module_id int8 DEFAULT 0 NOT NULL,
	module_name varchar(20) NULL,
	flag bpchar(1) NULL,
	CONSTRAINT gui_module_mast_pkey PRIMARY KEY (module_id)
);


-- Table: gui_submodule_mast

CREATE TABLE gui_submodule_mast (
	submodule_id int4 NOT NULL,
	module_id int4 NULL,
	submodule_name varchar(50) NOT NULL,
	flag bpchar(1) NULL,
	permission_display bpchar(1) NULL,
	CONSTRAINT gui_submodule_mast_pkey PRIMARY KEY (submodule_id)
);
CREATE INDEX gui_submodule_mast_submodule_name_module_id ON gui_submodule_mast USING btree (submodule_name, module_id);

-- Table: gui_user_permissions_det

CREATE TABLE gui_user_permissions_det (
	user_type_id int4 NULL,
	submodule_id int4 NULL,
	write_permission int4 NULL
);

/*==============================================================*/
/* Table: OBD_ALERT_MASTER                                      */
/*==============================================================*/

CREATE TABLE alert_master (
	event_no int8 NOT NULL,
	event_name varchar(25) NULL,
	description varchar(500) NULL,
	supported_clients int8 NULL,
	gui_disp_order int8 NULL,
	status int8 NULL,
	CONSTRAINT alert_master_pkey PRIMARY KEY (event_no)
);

/*==============================================================*/
/* Table: OBD_ALERT_EMAIL_DETAILS                               */
/*==============================================================*/

CREATE TABLE alert_email_details (
	event_no int8 NULL,
	email_dcs int8 NULL,
	email_orig_id varchar(21) NULL,
	email_subject varchar(50) NULL,
	email_body bytea NULL,
	email_footer bytea NULL,
	alert_super int8 NULL,
	alert_admin int8 NULL,
	CONSTRAINT fk_reference_18 FOREIGN KEY (event_no) REFERENCES alert_master(event_no) ON DELETE CASCADE ON UPDATE CASCADE
);
CREATE INDEX alert_email_details_event_no ON alert_email_details USING btree (event_no);

/*==============================================================*/
/* Table: OBD_ALERT_SMS_DETAILS                                 */
/*==============================================================*/


CREATE TABLE alert_sms_details (
	event_no int8 NULL,
	sms_dcs int8 NULL,
	sms_oa varchar(21) NULL,
	sms_ot int8 NULL,
	sms_np int8 NULL,
	sms_msg bytea NULL,
	alert_super int8 NULL,
	alert_admin int8 NULL,
	CONSTRAINT fk_reference_17 FOREIGN KEY (event_no) REFERENCES alert_master(event_no) ON DELETE CASCADE ON UPDATE CASCADE
);
CREATE INDEX alert_sms_details_event_no ON alert_sms_details USING btree (event_no);

/*==============================================================*/
/* Table: OBD_CLIENT_MAST                                       */
/*==============================================================*/

CREATE TABLE obd_client_mast (
	client_id bigserial NOT NULL,
	client_name varchar(20) NULL,
	email_id varchar(100) NULL,
	phone_num varchar(20) NULL,
	quota_type bpchar(1) DEFAULT 'P'::bpchar NULL,
	call_limit int8 DEFAULT 1 NULL,
	allocated_quota int8 DEFAULT 0 NULL,
	available_quota int8 DEFAULT 0 NULL,
	add_to_current_quota int8 DEFAULT 0 NULL,
	quota_reset_interval int8 DEFAULT 1 NULL,
	creation_date date NULL,
	activation_date date NULL,
	expiry_date date NULL,
	renewal_flag int2 DEFAULT 0 NULL,
	time_zone_flag int2 DEFAULT 0 NULL,
	gmt_time_zone_flag int2 DEFAULT 0 NULL,
	holiday_flag int2 DEFAULT 0 NULL,
	retry_policy_flag int2 DEFAULT 0 NULL,
	client_status int2 DEFAULT 0 NULL,
	inactive_reason int2 DEFAULT 0 NULL,
	priority int2 DEFAULT 0 NULL,
	"password" varchar(50) NULL,
	alert_events varchar(100) DEFAULT '0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000'::character varying NULL,
	alert_mode int2 DEFAULT 0 NULL,
	alert_flag varchar(20) DEFAULT '00000000000000000000'::character varying NULL,
	limit_control int4 DEFAULT 0 NULL,
	threshold_percentage int8 DEFAULT 75 NULL,
	in_progress int8 DEFAULT 0 NULL,
	file_max_parallel_limit int8 DEFAULT 1 NULL,
	check_time_zone int8 DEFAULT 1 NULL,
	CONSTRAINT obd_client_mast_pkey PRIMARY KEY (client_id)
);
/*==============================================================*/
/* Table: OBD_BL_MAST                                           */
/*==============================================================*/

CREATE TABLE obd_bl_mast (
	client_id int8 NOT NULL,
	dest_num varchar(20) NOT NULL,
	bl_wl_flag int2 DEFAULT 0 NULL,
	bl_reason varchar(100) NULL,
	bl_date timestamp NULL,
	bl_add_user_id int8 NULL,
	CONSTRAINT obd_bl_mast_pkey PRIMARY KEY (client_id, dest_num),
	CONSTRAINT fk_obd_subs_mast_client_id FOREIGN KEY (client_id) REFERENCES obd_client_mast(client_id) ON DELETE CASCADE ON UPDATE CASCADE
);

/*==============================================================*/
/* Table: OBD_DL_MAST                                           */
/*==============================================================*/
CREATE TABLE obd_dl_mast (
	dl_id bigserial NOT NULL,
	client_id int8 NULL,
	dl_type int2 DEFAULT 2 NULL,
	dl_name varchar(20) NOT NULL,
	no_of_param int2 DEFAULT 0 NULL,
	dl_description varchar(100) NULL,
	dl_creation_date timestamp NULL,
	dl_last_update_date timestamp NULL,
	dl_last_call_date timestamp NULL,
	min_time_zone int8 NULL,
	max_time_zone int8 NULL,
	dl_status int2 DEFAULT 0 NULL,
	param1_key varchar(30) NULL,
	param2_key varchar(30) NULL,
	param3_key varchar(30) NULL,
	param4_key varchar(30) NULL,
	param5_key varchar(30) NULL,
	CONSTRAINT obd_dl_mast_pkey PRIMARY KEY (dl_id),
	CONSTRAINT fk_obd_dl_mast_client_id FOREIGN KEY (client_id) REFERENCES obd_client_mast(client_id) ON DELETE CASCADE ON UPDATE CASCADE
);
/*==============================================================*/
/* Table: OBD_RETRY_POLICY                                      */
/*==============================================================*/

CREATE TABLE obd_retry_policy (
        retry_policy_id bigserial NOT NULL,
        client_id int8 NULL,
        policy_name varchar(20) NULL,
        policy_desc varchar(50) NULL,
        num_of_attempts int8 DEFAULT 0 NULL,
        no_answer_at1 int8 NULL,
        no_answer_at3 int8 NULL,
        no_answer_at4 int8 NULL,
        no_answer_at2 int8 NULL,
        no_answer_at5 int8 NULL,
        not_reach_at1 int8 NULL,
        not_reach_at2 int8 NULL,
        not_reach_at3 int8 NULL,
        not_reach_at4 int8 NULL,
        not_reach_at5 int8 NULL,
        subs_busy_at1 int8 NULL,
        subs_busy_at2 int8 NULL,
        subs_busy_at3 int8 NULL,
        subs_busy_at4 int8 NULL,
        subs_busy_at5 int8 NULL,
        switch_off_at1 int8 NULL,
        switch_off_at2 int8 NULL,
        switch_off_at3 int8 NULL,
        switch_off_at4 int8 NULL,
        switch_off_at5 int8 NULL,
        CONSTRAINT obd_retry_policy_pkey PRIMARY KEY (retry_policy_id),
        CONSTRAINT fk_obd_retry_policy_client_id FOREIGN KEY (client_id) REFERENCES obd_client_mast(client_id) ON DELETE CASCADE ON UPDATE CASCADE
);
CREATE INDEX obd_retry_policy_client_id ON obd_retry_policy USING btree (client_id);




CREATE TABLE obd_tts_voice_model (
        model_id int4 NOT NULL,
        model_name varchar(40) NOT NULL,
        model_value varchar(40) NOT NULL,
        CONSTRAINT obd_tts_voice_model_pk PRIMARY KEY (model_id)
);

CREATE TABLE voice_type_mast (
        voice_type_id int4 NOT NULL,
        voice_type_name varchar(100) NOT NULL,
        voice_value varchar(40) NOT NULL,
        CONSTRAINT voice_type_mast_pkey PRIMARY KEY (voice_type_id)
);

CREATE TABLE obd_model_voice_map (
        model_id int4 NOT NULL,
        voice_type_id int4 NOT NULL,
        CONSTRAINT pk_model_voice PRIMARY KEY (model_id, voice_type_id),
        CONSTRAINT fk_model FOREIGN KEY (model_id) REFERENCES obd_tts_voice_model(model_id) ON DELETE CASCADE ON UPDATE CASCADE,
        CONSTRAINT fk_voice FOREIGN KEY (voice_type_id) REFERENCES voice_type_mast(voice_type_id) ON DELETE CASCADE ON UPDATE CASCADE
);
/*==============================================================*/
/* Table: OBD_CAMPAIGN_MAST                                     */
/*==============================================================*/

CREATE TABLE obd_campaign_mast (
	client_id int8 NULL,
	camp_id bigserial NOT NULL,
	camp_name varchar(30) NOT NULL,
	camp_description varchar(100) NULL,
	creation_date timestamp NULL,
	last_update_date timestamp NULL,
	camp_status int2 DEFAULT '-1'::integer NULL,
	camp_type int2 DEFAULT 0 NULL,
	camp_appl_id int8 DEFAULT 0 NULL,
	caller_id varchar(20) NULL,
	gmt_time_zone_flag int2 DEFAULT 0 NULL,
	start_time timestamp NULL,
	control_time timestamp NULL,
	end_time timestamp NULL,
	launch_time timestamp NULL,
	rec_flag int2 DEFAULT 0 NULL,
	rec_file_format varchar(30) DEFAULT 'WAV'::character varying NULL,
	retry_policy_id int8 DEFAULT '-1'::integer NULL,
	camp_quota int8 DEFAULT 0 NULL,
	call_limit int8 DEFAULT 0 NULL,
	used_quota int8 DEFAULT 0 NULL,
	list_id int8 NULL,
	list_rec_count int8 DEFAULT 0 NULL,
	dialled_count int8 DEFAULT 0 NULL,
	first_attempt_count int8 DEFAULT 0 NULL,
	success_count int8 DEFAULT 0 NULL,
	failure_count int8 DEFAULT 0 NULL,
	calls_in_progress int8 DEFAULT 0 NULL,
	"sequence" int8 DEFAULT 0 NULL,
	alert_events varchar(100) DEFAULT '0000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000'::character varying NULL,
	alert_flag varchar(20) DEFAULT '00000000000000000000'::character varying NULL,
	disp_active int4 DEFAULT 0 NULL,
	voice_type_id int4 DEFAULT 0 NULL,
	model_id int4 DEFAULT 0 NULL,
	tts_msg varchar(500) NULL,
	CONSTRAINT obd_campaign_mast_pkey PRIMARY KEY (camp_id),
	CONSTRAINT fk_camp_client_id FOREIGN KEY (client_id) REFERENCES obd_client_mast(client_id) ON DELETE CASCADE ON UPDATE CASCADE,
	CONSTRAINT fk_camp_mast_list_id FOREIGN KEY (list_id) REFERENCES obd_dl_mast(dl_id) ON DELETE CASCADE ON UPDATE CASCADE,
	CONSTRAINT fk_campaign_model FOREIGN KEY (model_id) REFERENCES obd_tts_voice_model(model_id) ON DELETE CASCADE ON UPDATE CASCADE,
	CONSTRAINT fk_campaign_voice_type FOREIGN KEY (voice_type_id) REFERENCES voice_type_mast(voice_type_id) ON DELETE CASCADE ON UPDATE CASCADE,
	CONSTRAINT fk_obd_campaign_mast_ret_policy_id FOREIGN KEY (retry_policy_id) REFERENCES obd_retry_policy(retry_policy_id) ON DELETE CASCADE ON UPDATE CASCADE
);
CREATE INDEX obd_campaign_mast_client_id ON obd_campaign_mast USING btree (client_id);
CREATE INDEX obd_campaign_mast_list_id ON obd_campaign_mast USING btree (list_id);
CREATE INDEX obd_campaign_mast_retry_policy_id ON obd_campaign_mast USING btree (retry_policy_id);
/*==============================================================*/
/* Table: OBD_CLI_DETAILS                                       */
/*==============================================================*/
CREATE TABLE obd_cli_details (
	client_id int8 NOT NULL,
	caller_id varchar(20) NOT NULL,
	is_default int2 DEFAULT 0 NULL,
	cli_date timestamp NULL,
	cli_add_user_id int8 NULL,
	CONSTRAINT obd_cli_details_pkey PRIMARY KEY (client_id, caller_id),
	CONSTRAINT fk_cli_det_client_id FOREIGN KEY (client_id) REFERENCES 
	obd_client_mast(client_id) ON DELETE CASCADE ON UPDATE CASCADE
);


/*==============================================================*/
/* Table: OBD_DL_DETAILS                                        */
/*==============================================================*/
CREATE TABLE obd_dl_details (
	dl_id int8 NULL,
	dest_number varchar(20) NULL,
	dl_param1 varchar(30) NULL,
	dl_param5 varchar(30) NULL,
	dl_param4 varchar(30) NULL,
	dl_param3 varchar(30) NULL,
	dl_param2 varchar(30) NULL,
	CONSTRAINT fk_obd_dl_det_dl_id FOREIGN KEY (dl_id) REFERENCES obd_dl_mast(dl_id) ON DELETE CASCADE ON UPDATE CASCADE
);
CREATE INDEX obd_dl_details_dl_id ON obd_dl_details USING btree (dl_id);



/*==============================================================*/
/* Table: OBD_GMT_TIMEZONE                                      */
/*==============================================================*/
CREATE TABLE obd_gmt_timezone (
	tz_id int8 NOT NULL,
	tz_name varchar(30) NULL,
	time_zone int8 NULL,
	tz_description varchar(100) NULL,
	tz_country varchar(50) NULL,
	CONSTRAINT obd_gmt_timezone_pkey PRIMARY KEY (tz_id)
);

/*==============================================================*/
/* Table: HOLIDAY_MAST                                      */
/*==============================================================*/
CREATE TABLE holiday_mast (
        holiday_id bigserial NOT NULL,
        holiday_date date NULL,
        description varchar(20) NULL,
        CONSTRAINT holiday_mast_pkey PRIMARY KEY (holiday_id)
);


/*==============================================================*/
/* Table: OBD_HOLIDAY_DETAILS                                   */
/*==============================================================*/


CREATE TABLE holiday_details (
	holiday_det_id bigserial NOT NULL,
	holiday_id int8 NULL,
	client_id int8 NULL,
	CONSTRAINT holiday_details_pkey PRIMARY KEY (holiday_det_id),
	CONSTRAINT fk_holiday_det_client_id FOREIGN KEY (client_id) REFERENCES obd_client_mast(client_id) ON DELETE CASCADE ON UPDATE CASCADE,
	CONSTRAINT fk_holiday_det_holiday_id FOREIGN KEY (holiday_id) REFERENCES holiday_mast(holiday_id) ON DELETE CASCADE ON UPDATE CASCADE
);
CREATE INDEX holiday_details_client_id ON holiday_details USING btree (client_id);
CREATE INDEX holiday_details_holiday_id ON holiday_details USING btree (holiday_id);


/*==============================================================*/
/* Table: OBD_QL_TYPE1                                          */
/*==============================================================*/
CREATE TABLE obd_ql_type1 (
	client_id int8 NULL,
	ql_app_id bigserial NOT NULL,
	audio_file varchar(150) NULL,
	dtmf_enabled int2 NULL,
	vxml_app_dir varchar(150) NULL,
	status int2 NULL,
	CONSTRAINT obd_ql_type1_pkey PRIMARY KEY (ql_app_id)
);

/*==============================================================*/
/* Table: OBD_QL_TYPE2_MAST                                     */
/*==============================================================*/

CREATE TABLE obd_ql_type2_mast (
        client_id int8 NULL,
        ql_app_id bigserial NOT NULL,
        ql_app_name varchar(50) NULL,
        vxml_app_dir varchar(150) NULL,
        language_id int8 NULL,
        num_of_prompts int2 NULL,
        param_count int2 NULL,
        status int2 NULL,
        CONSTRAINT obd_ql_type2_mast_pkey PRIMARY KEY (ql_app_id)
);


/*==============================================================*/
/* Table: OBD_QL_TYPE2_DETAILS                                  */
/*==============================================================*/

CREATE TABLE obd_ql_type2_details (
	ql_app_id int8 NOT NULL,
	sequence_num int2 NOT NULL,
	prompt_type int2 DEFAULT 0 NULL,
	prompt_name varchar(200) NULL,
	param_format varchar(50) NULL,
	CONSTRAINT obd_ql_type2_details_pkey PRIMARY KEY (ql_app_id, sequence_num),
	CONSTRAINT fk_ql_type2_app_id FOREIGN KEY (ql_app_id) REFERENCES obd_ql_type2_mast(ql_app_id) ON DELETE CASCADE ON UPDATE CASCADE
);
/*==============================================================*/
/* Table: OBD_QL_TYPE3_MAST                                     */
/*==============================================================*/
CREATE TABLE obd_ql_type3_mast (
        client_id int8 NULL,
        ql_app_id bigserial NOT NULL,
        ql_app_name varchar(50) NULL,
        vxml_app_dir varchar(150) NULL,
        language_id int8 NULL,
        welcome_prompt varchar(150) NULL,
        num_of_prompts int2 NULL,
        reprompt_attempts int2 NULL,
        invalid_prompt varchar(150) NULL,
        noinput_prompt varchar(150) NULL,
        status int2 NULL,
        CONSTRAINT obd_ql_type3_mast_pkey PRIMARY KEY (ql_app_id)
);


/*==============================================================*/
/* Table: OBD_QL_TYPE3_DETAILS                                  */
/*==============================================================*/
CREATE TABLE obd_ql_type3_details (
	ql_app_id int8 NOT NULL,
	sequence_num int2 NOT NULL,
	prompt varchar(150) DEFAULT '0'::character varying NULL,
	dtmf varchar(1) NULL,
	short_code varchar(20) NULL,
	keyword varchar(140) NULL,
	confirmation_prompt varchar(150) NULL,
	CONSTRAINT obd_ql_type3_details_pkey PRIMARY KEY (ql_app_id, sequence_num),
	CONSTRAINT fk_ql_type3_app_id FOREIGN KEY (ql_app_id) REFERENCES obd_ql_type3_mast(ql_app_id) ON DELETE CASCADE ON UPDATE CASCADE
);

/*==============================================================*/
/* Table: OBD_SCHEDULE                                          */
/*==============================================================*/
CREATE TABLE obd_schedule (
	schedule_id bigserial NOT NULL,
	camp_id int8 NULL,
	schedule_mode int2 DEFAULT 0 NULL,
	start_time timestamp NULL,
	end_time timestamp NULL,
	dispatch_time timestamp NULL,
	call_attempts int8 DEFAULT 0 NULL,
	caller_id varchar(20) NULL,
	dial_number varchar(20) NULL,
	param_1 varchar(20) NULL,
	param_2 varchar(30) NULL,
	param_3 varchar(30) NULL,
	param_4 varchar(30) NULL,
	param_5 varchar(30) NULL,
	schedule_status int2 DEFAULT 0 NULL,
	error_id int8 DEFAULT 0 NULL,
	call_duration int8 DEFAULT 0 NULL,
	setup_duration int8 DEFAULT 0 NULL,
	dtmf_rcvd varchar(20) NULL,
	device_status int2 DEFAULT 0 NULL,
	tts_enabled int2 DEFAULT 0 NULL,
	param_6 varchar(500) NULL,
	wav_enabled int4 DEFAULT 0 NULL,
	tts_retry_enabled int4 DEFAULT 0 NULL,
	CONSTRAINT obd_schedule_pkey PRIMARY KEY (schedule_id),
	CONSTRAINT fk_obd_schedule_camp_id FOREIGN KEY (camp_id) REFERENCES obd_campaign_mast(camp_id) ON DELETE CASCADE ON UPDATE CASCADE
);
CREATE INDEX obd_schedule_camp_id ON obd_schedule USING btree (camp_id);
CREATE INDEX obd_schedule_schedule_status ON obd_schedule USING btree (schedule_status);


/*==============================================================*/
/* Table: OBD_SCHEDULE_ATTEMPT                                  */
/*==============================================================*/

CREATE TABLE obd_schedule_attempt (
	schedule_id int8 NULL,
	start_time timestamp NULL,
	end_time timestamp NULL,
	dispatch_time timestamp NULL,
	call_duration int8 NULL,
	call_attempts int8 NULL,
	schedule_status int2 NULL,
	error_id int8 NULL,
	dtmf_rcvd varchar(20) NULL,
	device_status int2 DEFAULT 0 NULL,
	CONSTRAINT fk_obd_schedule_retry_schedule_id FOREIGN KEY (schedule_id) REFERENCES obd_schedule(schedule_id) ON DELETE CASCADE ON UPDATE CASCADE
);
CREATE INDEX obd_schedule_attempt_schedule_id ON obd_schedule_attempt USING btree (schedule_id);

/*==============================================================*/
/* Table: OBD_SCHEDULE_HISTORY                                  */
/*==============================================================*/
CREATE TABLE obd_schedule_history (
	schedule_id bigserial NOT NULL,
	camp_id int8 NULL,
	schedule_mode int2 DEFAULT 0 NULL,
	start_time timestamp NULL,
	end_time timestamp NULL,
	dispatch_time timestamp NULL,
	call_attempts int8 DEFAULT 0 NULL,
	caller_id varchar(20) NULL,
	dial_number varchar(20) NULL,
	param_1 varchar(30) NULL,
	param_2 varchar(30) NULL,
	param_3 varchar(30) NULL,
	param_4 varchar(30) NULL,
	param_5 varchar(30) NULL,
	schedule_status int2 DEFAULT 0 NULL,
	error_id int8 DEFAULT 0 NULL,
	call_duration int8 DEFAULT 0 NULL,
	setup_duration int8 DEFAULT 0 NULL,
	dtmf_rcvd varchar(20) NULL,
	device_status int2 DEFAULT 0 NULL,
	CONSTRAINT obd_schedule_history_pkey PRIMARY KEY (schedule_id)
);

/*==============================================================*/
/* Table: TIME_ZONE_MAST                                    */
/*==============================================================*/

CREATE TABLE time_zone_mast (
        tzno bigserial NOT NULL,
        tzname varchar(50) NULL,
        starttime timestamp NULL,
        endtime timestamp NULL,
        CONSTRAINT time_zone_mast_pkey PRIMARY KEY (tzno)
);
/*==============================================================*/
/* Table: TIME_ZONE_DETAILS                                 */
/*==============================================================*/
CREATE TABLE time_zone_details (
	tzno int8 NULL,
	client_id int8 NULL,
	tz_rule int8 DEFAULT 0 NULL,
	CONSTRAINT fk_time_zone_det_client_id FOREIGN KEY (client_id) REFERENCES obd_client_mast(client_id) ON DELETE CASCADE ON UPDATE CASCADE,
	CONSTRAINT fk_time_zone_det_tzno FOREIGN KEY (tzno) REFERENCES time_zone_mast(tzno) ON DELETE CASCADE ON UPDATE CASCADE
);
CREATE INDEX time_zone_details_client_id ON time_zone_details USING btree (client_id);
CREATE INDEX time_zone_details_tzno ON time_zone_details USING btree (tzno);


CREATE TABLE ivr_lang_mast(
        lang_id int NOT NULL,
        lang varchar(30) NOT NULL,
        status smallint NOT NULL,
        lang_dir varchar(10) NOT NULL,
        lang_sort_order smallint NOT NULL,
        PRIMARY KEY (lang_id)
);

CREATE TABLE speak_format_display (
        speak_id bigserial NOT NULL,
        "type" varchar(20) NULL,
        "format" text NULL,
        display_order int8 NULL,
        CONSTRAINT speak_format_display_pkey PRIMARY KEY (speak_id)
);



CREATE TABLE addressbook_mast (
	client_id int8 NOT NULL,
	mobile_no varchar(20) NOT NULL,
	first_name varchar(50) NOT NULL,
	middle_name varchar(20) NULL,
	last_name varchar(50) NULL,
	email_id varchar(50) NULL,
	home_contact_no varchar(20) DEFAULT '00000000000000000000'::character varying NULL,
	birth_date timestamp NULL,
	anniversary_date timestamp NULL,
	address varchar(50) NULL,
	group_id varchar(30) DEFAULT '000000000000000000000000000000'::character varying NULL,
	addressbook_id bigserial NOT NULL,
	department varchar(20) NULL,
	CONSTRAINT addressbook_mast_pkey PRIMARY KEY (addressbook_id),
	CONSTRAINT fk_client_id_addrs_mast FOREIGN KEY (client_id) REFERENCES obd_client_mast(client_id)
);


CREATE TABLE group_mast (
	client_id int8 NOT NULL,
	group_id int8 NOT NULL,
	group_name varchar(20) NULL,
	total_count int8 DEFAULT 0 NULL,
	CONSTRAINT fk_client_id_group_mast FOREIGN KEY (client_id) REFERENCES obd_client_mast(client_id)
);


CREATE TABLE obd_tts_type_mast (
	ql_app_id bigserial NOT NULL,
	audio_file varchar(150) NULL,
	vxml_app_dir varchar(150) NULL,
	status int2 NULL,
	CONSTRAINT obd_tts_type_mast_pkey PRIMARY KEY (ql_app_id)
);

CREATE TABLE template_mast (
	template_id bigserial NOT NULL,
	template_name varchar(60) NOT NULL,
	client_id int8 NULL,
	template_message varchar(1500) NULL,
	language_id int8 NULL,
	sub_cat_id int8 NULL,
	static_template int8 DEFAULT 0 NULL,
	template_index int8 NULL,
	CONSTRAINT client_canned_msg_pkey PRIMARY KEY (template_id, template_name),
	CONSTRAINT fk_client_c_fk_client_client_m FOREIGN KEY (client_id) REFERENCES obd_client_mast(client_id) ON DELETE CASCADE
);


CREATE TABLE procedure_exc_time (
	proc_name varchar(50) NULL,
	from_date timestamp NULL
);


