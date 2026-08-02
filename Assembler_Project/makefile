CC = gcc
CFLAGS = -g -ansi -Wall -pedantic -I./Headers
SRCDIR = src
INCDIR = Headers
OBJDIR = obj

OBJS = $(OBJDIR)/main.o $(OBJDIR)/pre_assembler.o $(OBJDIR)/first_pass.o \
       $(OBJDIR)/second_pass.o $(OBJDIR)/symbol_table.o $(OBJDIR)/utils.o \
       $(OBJDIR)/output.o $(OBJDIR)/errors.o $(OBJDIR)/macro_table.o

TARGET = assembler

all: $(OBJDIR) $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(TARGET)

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJDIR):
	mkdir -p $(OBJDIR)

clean:
	rm -rf $(OBJDIR) $(TARGET)