include $(TOPDIR)/rules.mk

PKG_NAME:=ubus-esp-module
PKG_VERSION:=1.0.0
PKG_RELEASE:=1

PKG_SOURCE_PROTO:=git
PKG_SOURCE_URL:=http://84.15.161.187/matbin/ubus-esp-module
PKG_SOURCE_VERSION:=5a497e38a60c04a8586ef520351efbf2dc2f32de
PKG_SOURCE_SUBDIR:=$(PKG_NAME)
PKG_SOURCE:=$(PKG_NAME)-$(PKG_VERSION).tar.gz

PKG_LICENSE:=MIT
PKG_LICENSE_FILES:=LICENSE

CMAKE_INSTALL:=1
CMAKE_BINARY_SUBDIR:=build

include $(INCLUDE_DIR)/package.mk
include $(INCLUDE_DIR)/cmake.mk

CMAKE_OPTIONS += -DCMAKE_INSTALL_PREFIX=/usr

define Package/ubus-esp-module
  SECTION:=utils
  CATEGORY:=Utilities
  TITLE:=ESP module for ubus
  DEPENDS:=+libubus +libubox +libblobmsg +libblobmsg-json +libserialport
endef


define Package/ubus-esp-module/description
	Allows you to send commands to ESP devices over ubus
endef

define Package/ubus-esp-module/install
	$(INSTALL_DIR) $(1)/usr/bin
	$(INSTALL_BIN) $(PKG_BUILD_DIR)/build/uespm $(1)/usr/bin
	
	$(INSTALL_DIR) $(1)/etc/init.d
	$(INSTALL_BIN) ./files/ubus-esp-module.init $(1)/etc/init.d/ubus-esp-module
endef

$(eval $(call BuildPackage,ubus-esp-module))