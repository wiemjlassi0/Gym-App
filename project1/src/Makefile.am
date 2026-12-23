## Process this file with automake to produce Makefile.in

INCLUDES = \
	-DPACKAGE_DATA_DIR=\""$(datadir)"\" \
	-DPACKAGE_LOCALE_DIR=\""$(prefix)/$(DATADIRNAME)/locale"\" \
	-DGLADE_FILE=\""$(abs_top_srcdir)/test1.glade"\" \
	@PACKAGE_CFLAGS@

bin_PROGRAMS = test1

test1_SOURCES = \
	main.c \
	trainer.c trainer.h \
	interface.c interface.h \
	callbacks.c callbacks.h

test1_LDADD = @PACKAGE_LIBS@ $(INTLLIBS)

