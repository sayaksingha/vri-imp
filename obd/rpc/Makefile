# @(#) $Id: Makefile,v 1.1.4.3 2016/04/12 21:59:57 shijuc Exp $
 
ROOTDIR = $(PROJ_HOME)

include $(ROOTDIR)/makeutil/header.mod

DEFS +=  #-DRRS_INTEGRATION_REQUIRED # -DSCTR_INTEGRATION_REQUIRED #-DCOMVERSE_SMSC 

LDFLAGS = -ldl

#################################################################
# define the list of source files.
SRCS =   ObdRpcReq_xdr.c\
         ObdRpcReqServerProc.c\
         ObdRpcReq_svc.c\
         ObdRpcReq_clnt.c\
         ObdRpcReqClient.c

SRCS := $(SRCS:%=$(SRCDIR)/%)

#################################################################
# define the include flags.
INCLFLAGS = -I include\
            -I $(PROJ_HOME)/obd/obdutil/include\
            -I $(PROJ_HOME)/obd/include\
            -I $(PROJ_HOME)/include\
            -I $(PROJ_HOME)/db/include\
            -I $(PROJ_HOME)/ivrutil/include\
            -I $(PROJ_HOME)/obd/db/include\
            -I $(CGW_HOME)/include \
            -I $(CGW_HOME)/cgwapi/include \
            -I $(CGW_HOME)/cgwutil/include \
            -I $(GGI_HOME)/include \
            -I $(GGI_HOME)/ggiutil/include \
            -I $(GGI_HOME)/db/include \
            -I $(GATEWAY_HOME)/base/include\
            -I $(GATEWAY_HOME)/include\
            -I $(TPDIR)/SQLAPI/include \
            -I $(UTILDIR)/include \
            -I $(UTILDIR)/msgq/include \
            -I $(UTILDIR)/shmq/include \
            -I $(UTILDIR)/semaphore/include \
            -I $(UTILDIR)/datastructures/include \
	     -I /usr/include/tirpc\
	     -I $(UTILDIR)/strtok/include \
            -I $(UTILDIR)/socket/include \
            -I $(UTILDIR)/trace/include \
            -I $(UTILDIR)/timer/include \
            -I $(UTILDIR)/octet/include/ \
            -I $(UTILDIR)/filedeletion/include \
            -I $(UTILDIR)/configinfo/include \
            -I $(UTILDIR)/protocolstack/include \
            -I $(UTILDIR)/diskmonitor/include \
            -I $(UTILDIR)/processlock/include \
            -I $(UTILDIR)/diskbuffer/include \
            -I $(UTILDIR)/log/include\
	    -I $(UTILDIR)/db/include\
	    -I $(UTILDIR)/tssutil/include\
	    -I $(UTILDIR)/peg/include\
	    -I $(SS7_HOME)/include\
            -I $(SS7_HOME)/ss7util/include\
            -I $(SS7_HOME)/Telesoft/include \
            -I $(SS7_HOME)/db/include \
            -I $(TPDIR)/SQLAPI/include\
            -I $(TPDIR)/TDAPI/include\
            -I ../include\
            -I ../util/include\
            -I ../db/include\
            -I ../protocol/include\

# define the library flags.

# define the library flags.
ifneq (,$(findstring 64,$(shell getconf LONG_BIT) ))
        LIBDL=-ldl
        LIBPTHREAD=/usr/lib64/libpthread.so
        LIBSSL=/usr/lib64/libssl.so
        LIBCURL=/usr/lib64/libcurl.so
else
        LIBDL=/usr/lib/libdl.a
        LIBPTHREAD=/usr/lib/libpthread.so
        LIBSSL=/usr/lib/libssl.so
        LIBCURL=/usr/lib/libcurl.so
endif

LIBFLAGS = ../obdutil/lib/libObdUtil.a\
           $(UTILDIR)/lib/libutil.a\
           ../db/lib/libObdDbMgr.a\
           $(TPDIR)/SQLAPI/lib/libsqlapi.a\
           $(SS7_HOME)/ss7util/lib/libSs7Util.a\
           $(SS7_HOME)/protocol/map/lib/libMapApi.a\
           $(GGI_HOME)/ggiutil/lib/libGgiUtil.a \
           $(GGI_HOME)/ggiutil/lib/libGgiApi.a \
           $(GGI_HOME)/db/lib/libGgiDb.a\
           $(PROJ_HOME)/db/lib/libIvrDbMgr.a\
           $(PROJ_HOME)/ivrutil/lib/libIvrUtil.a\
           $(PROJ_HOME)/obd/obdutil/lib/libObdUtil.a\
           $(PROJ_HOME)/obd/obdutil/lib/libObdResPool.a\
           $(PROJ_HOME)/obd/obdutil/lib/libObdSharePool.a\
           $(PROJ_HOME)/obd/obdutil/lib/libObdChannelTpt.a\
           $(PROJ_HOME)/obd/obdutil/lib/libObdChannApi.a\
           $(MEDIA_HOME)/media/interface/lib/libIvrMedia.a\
           $(MEDIA_HOME)/media/mediautil/lib/libMediaUtil.a\
           $(PROJ_HOME)/obd/db/lib/libObdDbMgr.a\
           $(TPDIR)/SQLAPI/lib/libsqlapi.a\
           $(PROJ_HOME)/billing/lib/libBillingApi.a\
           $(LIBDL)\
           $(LIBSSL)\
           $(LIBPTHREAD)\
           $(LIBCURL)
           #/usr/lib64/libssl.so\
           /usr/lib/x86_64-redhat-linux5E/lib64/libdl.a\

LIBDIR = lib

################################################################# 
# list of generated object files.
OBJS1 = ObdRpcReqServerProc.o\
        ObdRpcReq_svc.o\
        ObdRpcReq_xdr.o\

OBJS1 := $(OBJS1:%=$(OBJDIR)/%)

# output file name.
OFILE1 = OBD_RpcAlrtServer

LIBS1 = $(ROOTDIR)/obd/obdutil/lib/libObdUtil.a

# Program dependencies
$(OFILE1): $(BINDIR)/$(OFILE1)
$(BINDIR)/$(OFILE1): $(OBJS1) $(LIBS1)

################################################################# 
# list of generated object files.
OBJS2 = ObdRpcReqClient.o\
        ObdRpcReq_xdr.o\
        ObdRpcReq_clnt.o\

OBJS2 := $(OBJS2:%=$(OBJDIR)/%)

# output file name.
OFILE2 = OBD_RpcAlrtClient   

LIBS2 = $(ROOTDIR)/obd/obdutil/lib/libObdUtil.a

# Program dependencies
$(OFILE2): $(BINDIR)/$(OFILE2)
$(BINDIR)/$(OFILE2): $(OBJS2) $(LIBS2)

################################################################# 
# List of all object files
OBJS =  $(OBJS1) $(OBJS2) 

# List of all executables to be created
PROG =  $(OFILE1) $(OFILE2) 
PROG := $(PROG:%=$(BINDIR)/%)  

# List of all libraries to be created
OLIB = 
OLIB := $(OLIB:%=$(LIBDIR)/%)

#################################################################

include $(ROOTDIR)/makeutil/footer.mod
