TARGET = stm32f401
CC      = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE    = arm-none-eabi-size
CPU_FLAGS = -mcpu=cortex-m4 -mthumb -mfpu=fpv4-sp-d16 -mfloat-abi=hard
CFLAGS  = $(CPU_FLAGS) -ffreestanding -Wall -Wextra -O3 -g3
CFLAGS += -ffunction-sections -fdata-sections
CFLAGS += -DSTM32F401xC
CFLAGS += -Wno-main-return-type
INCLUDES = -Iincludes -Iincludes/cmsis
OPENOCD = openocd
OPENOCD_INTERFACE = interface/cmsis-dap.cfg
OPENOCD_TARGET = target/stm32f4x.cfg
OPENOCD_ARGS = -c "transport select swd" -c "adapter speed 1000"
LDFLAGS = $(CPU_FLAGS) -T STM32F401xD.ld
LDFLAGS += -nostdlib
LDFLAGS += -Wl,--gc-sections -Wl,-Map=$(BUILD_DIR)/$(TARGET).map

SRCS = src/main.c \
       src/system_stm32f4xx.c \
       src/startup_stm32f401xc.s

BUILD_DIR = build
OBJS = $(addprefix $(BUILD_DIR)/, $(notdir $(SRCS:.c=.o)))
OBJS := $(OBJS:.s=.o)

vpath %.c src
vpath %.s src

all: $(BUILD_DIR)/$(TARGET).elf $(BUILD_DIR)/$(TARGET).bin $(BUILD_DIR)/$(TARGET).hex

$(BUILD_DIR)/%.o: %.c | $(BUILD_DIR)
	@echo "Compiling $<..."
	$(CC) -c $(CFLAGS) $(INCLUDES) $< -o $@

$(BUILD_DIR)/%.o: %.s | $(BUILD_DIR)
	@echo "Assembling $<..."
	$(CC) -c $(CFLAGS) $(INCLUDES) $< -o $@

$(BUILD_DIR)/$(TARGET).elf: $(OBJS)
	@echo "Linking $@..."
	$(CC) $(OBJS) $(LDFLAGS) -o $@
	$(SIZE) $@

$(BUILD_DIR)/%.bin: $(BUILD_DIR)/%.elf
	$(OBJCOPY) -O binary $< $@

$(BUILD_DIR)/%.hex: $(BUILD_DIR)/%.elf
	$(OBJCOPY) -O ihex $< $@

$(BUILD_DIR):
	mkdir -p $@

clean:
	rm -rf $(BUILD_DIR)

flash: $(BUILD_DIR)/$(TARGET).elf
	$(OPENOCD) \
		-f $(OPENOCD_INTERFACE) \
		$(OPENOCD_ARGS) \
		-f $(OPENOCD_TARGET) \
		-c "program $< verify reset exit"

.PHONY: all clean flash
