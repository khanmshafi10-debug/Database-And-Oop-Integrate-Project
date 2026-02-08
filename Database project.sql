

CREATE DATABASE Network_Simulators;
GO

USE Network_Simulators;
GO

-- Base device table (common attributes for all devices)
CREATE TABLE Devices (
    device_id VARCHAR(20) PRIMARY KEY,
    name VARCHAR(50) NOT NULL,
    type VARCHAR(20) NOT NULL CHECK (type IN ('Router', 'Switch', 'Firewall', 'Server', 'PC', 'NAS')),
    manufacturer VARCHAR(30),
    model VARCHAR(30),
    is_on BIT DEFAULT 0,
    power_on_time DATETIME,
    created_at DATETIME DEFAULT GETDATE()
);

-- Router specific attributes
CREATE TABLE Routers (
    router_id VARCHAR(20) PRIMARY KEY,
    firmware VARCHAR(30),
    firewall_enabled BIT DEFAULT 1,
    packets_sent INT DEFAULT 0,
    FOREIGN KEY (router_id) REFERENCES Devices(device_id) ON DELETE CASCADE
);

-- Router routing table entries
CREATE TABLE RouterRoutes (
    route_id INT IDENTITY(1,1) PRIMARY KEY,
    router_id VARCHAR(20) NOT NULL,
    network VARCHAR(20) NOT NULL,
    gateway VARCHAR(20) NOT NULL,
    FOREIGN KEY (router_id) REFERENCES Routers(router_id) ON DELETE CASCADE
);

-- Switch specific attributes
CREATE TABLE Switches (
    switch_id VARCHAR(20) PRIMARY KEY,
    stp_enabled BIT DEFAULT 1, -- Spanning Tree Protocol
    frames_sent INT DEFAULT 0,
    port_count INT DEFAULT 48,
    FOREIGN KEY (switch_id) REFERENCES Devices(device_id) ON DELETE CASCADE
);

-- Switch port connections
CREATE TABLE SwitchPorts (
    port_id INT IDENTITY(1,1) PRIMARY KEY,
    switch_id VARCHAR(20) NOT NULL,
    port_num INT NOT NULL,
    is_active BIT DEFAULT 0,
    speed INT DEFAULT 1000, -- Mbps
    connected_device VARCHAR(20),
    FOREIGN KEY (switch_id) REFERENCES Switches(switch_id) ON DELETE CASCADE,
  /*  FOREIGN KEY (connected_device) REFERENCES Devices(device_id) ON DELETE SET NULL*/
);

-- Firewall specific attributes
CREATE TABLE Firewalls (
    firewall_id VARCHAR(20) PRIMARY KEY,
    ids_enabled BIT DEFAULT 1, -- Intrusion Detection
    blocks INT DEFAULT 0,
    FOREIGN KEY (firewall_id) REFERENCES Devices(device_id) ON DELETE CASCADE
);

-- Firewall rules
CREATE TABLE FirewallRules (
    rule_id INT IDENTITY(1,1) PRIMARY KEY,
    firewall_id VARCHAR(20) NOT NULL,
    service VARCHAR(20) NOT NULL,
    is_allowed BIT DEFAULT 0,
    FOREIGN KEY (firewall_id) REFERENCES Firewalls(firewall_id) ON DELETE CASCADE
);

-- Device connections (general)
CREATE TABLE DeviceLinks (
    link_id INT IDENTITY(1,1) PRIMARY KEY,
    device1_id VARCHAR(20) NOT NULL,
    device2_id VARCHAR(20) NOT NULL,
    link_type VARCHAR(20),
    FOREIGN KEY (device1_id) REFERENCES Devices(device_id),
    FOREIGN KEY (device2_id) REFERENCES Devices(device_id),
    CHECK (device1_id <> device2_id)
);

-- System logs
CREATE TABLE Logs (
    log_id INT IDENTITY(1,1) PRIMARY KEY,
    log_time DATETIME DEFAULT GETDATE(),
    severity VARCHAR(10) CHECK (severity IN ('INFO', 'WARN', 'ERROR')),
    message VARCHAR(255),
    device_id VARCHAR(20),
    FOREIGN KEY (device_id) REFERENCES Devices(device_id) ON DELETE SET NULL
);

-- Admin settings
CREATE TABLE AdminSettings (
    setting_id INT IDENTITY(1,1) PRIMARY KEY,
    admin_pass VARCHAR(50) DEFAULT 'admin123',
    config_path VARCHAR(100) DEFAULT 'network_config.cfg',
    last_updated DATETIME DEFAULT GETDATE()
);

-- Clear tables in proper order
DELETE FROM FirewallRules;
DELETE FROM Firewalls;
DELETE FROM RouterRoutes;
DELETE FROM Routers;
DELETE FROM SwitchPorts;
DELETE FROM Switches;
DELETE FROM DeviceLinks;
DELETE FROM Logs;
DELETE FROM Devices;
DELETE FROM AdminSettings;

-- Insert all devices including end devices
INSERT INTO Devices (device_id, name, type, manufacturer, model, is_on, power_on_time)
VALUES
-- Network Devices
('RT-001', 'Main Core Router', 'Router', 'Cisco', 'Catalyst 9500', 1, '2023-01-10 08:00:00'),
('RT-002', 'Backup Core Router', 'Router', 'Cisco', 'Catalyst 9500', 1, '2023-01-10 08:15:00'),
('SW-001', 'Core Distribution Switch', 'Switch', 'Cisco', 'Nexus 9300', 1, '2023-01-10 08:30:00'),
('FW-001', 'Primary Firewall', 'Firewall', 'Palo Alto', 'PA-5260', 1, '2023-01-10 09:00:00'),
('FW-002', 'Secondary Firewall', 'Firewall', 'Palo Alto', 'PA-5260', 1, '2023-01-10 09:15:00'),
('RT-101', 'Building A Router', 'Router', 'Juniper', 'MX204', 1, '2023-02-01 07:30:00'),
('SW-101', 'Building A Main Switch', 'Switch', 'Juniper', 'EX4300', 1, '2023-02-01 07:45:00'),
('SW-102', 'Building A Floor 1 Switch', 'Switch', 'Cisco', 'Catalyst 9300', 1, '2023-02-01 08:00:00'),
('SW-103', 'Building A Floor 2 Switch', 'Switch', 'Cisco', 'Catalyst 9300', 1, '2023-02-01 08:15:00'),
('FW-101', 'Building A Firewall', 'Firewall', 'Fortinet', 'FortiGate 100F', 1, '2023-02-01 08:30:00'),
('RT-201', 'Building B Router', 'Router', 'Cisco', 'ISR 4451', 1, '2023-02-15 09:00:00'),
('SW-201', 'Building B Main Switch', 'Switch', 'Cisco', 'Catalyst 9300', 1, '2023-02-15 09:15:00'),
('SW-202', 'Building B Floor 1 Switch', 'Switch', 'HPE', 'Aruba 2930F', 1, '2023-02-15 09:30:00'),
('SW-203', 'Building B Floor 2 Switch', 'Switch', 'HPE', 'Aruba 2930F', 1, '2023-02-15 09:45:00'),
('FW-201', 'Building B Firewall', 'Firewall', 'Fortinet', 'FortiGate 100F', 1, '2023-02-15 10:00:00'),
('RT-DC1', 'Data Center Router', 'Router', 'Cisco', 'Nexus 9504', 1, '2023-03-01 10:00:00'),
('SW-DC1', 'Data Center Core Switch', 'Switch', 'Cisco', 'Nexus 3172', 1, '2023-03-01 10:15:00'),
('SW-DC2', 'Data Center Storage Switch', 'Switch', 'Cisco', 'Nexus 3172', 1, '2023-03-01 10:30:00'),
('FW-DC1', 'Data Center Firewall', 'Firewall', 'Palo Alto', 'PA-5200', 1, '2023-03-01 10:45:00'),
('IDS-DC1', 'Data Center IDS', 'Firewall', 'Palo Alto', 'PA-5200', 1, '2023-03-01 11:00:00'),
('RT-RO1', 'Branch Office Router', 'Router', 'Ubiquiti', 'EdgeRouter Pro', 1, '2023-04-01 08:00:00'),
('SW-RO1', 'Branch Office Switch', 'Switch', 'Ubiquiti', 'USW-Pro-48', 1, '2023-04-01 08:15:00'),
('FW-RO1', 'Branch Office Firewall', 'Firewall', 'Ubiquiti', 'UniFi Dream Machine', 1, '2023-04-01 08:30:00'),
('RT-RO2', 'Backup Site Router', 'Router', 'MikroTik', 'CCR1036', 0, NULL),
('SW-RO2', 'Backup Site Switch', 'Switch', 'MikroTik', 'CRS354', 0, NULL),

-- End Devices
('PC-101', 'Building A PC 101', 'PC', 'Dell', 'OptiPlex', 1, '2023-02-01 09:00:00'),
('PC-102', 'Building A PC 102', 'PC', 'Dell', 'OptiPlex', 1, '2023-02-01 09:15:00'),
('PC-103', 'Building A PC 103', 'PC', 'HP', 'EliteDesk', 1, '2023-02-01 09:30:00'),
('PC-104', 'Building A PC 104', 'PC', 'HP', 'EliteDesk', 1, '2023-02-01 09:45:00'),
('PC-201', 'Building B PC 201', 'PC', 'Lenovo', 'ThinkCentre', 1, '2023-02-15 11:00:00'),
('PC-202', 'Building B PC 202', 'PC', 'Lenovo', 'ThinkCentre', 1, '2023-02-15 11:15:00'),
('PC-203', 'Building B PC 203', 'PC', 'Apple', 'iMac', 1, '2023-02-15 11:30:00'),
('PC-204', 'Building B PC 204', 'PC', 'Apple', 'iMac', 1, '2023-02-15 11:45:00'),
('SRV-01', 'Data Center Server 1', 'Server', 'Dell', 'PowerEdge', 1, '2023-03-01 11:15:00'),
('SRV-02', 'Data Center Server 2', 'Server', 'Dell', 'PowerEdge', 1, '2023-03-01 11:30:00'),
('NAS-01', 'Data Center NAS 1', 'NAS', 'Synology', 'RS3621', 1, '2023-03-01 11:45:00'),
('NAS-02', 'Data Center NAS 2', 'NAS', 'Synology', 'RS3621', 1, '2023-03-01 12:00:00'),
('PC-RO1', 'Branch Office PC', 'PC', 'HP', 'ProDesk', 1, '2023-04-01 09:00:00');

-- Insert routers
INSERT INTO Routers (router_id, firmware, firewall_enabled, packets_sent)
VALUES
('RT-001', 'IOS-XE 17.06', 1, 1250000),
('RT-002', 'IOS-XE 17.06', 1, 1180000),
('RT-101', 'JunOS 20.4', 1, 850000),
('RT-201', 'IOS-XE 16.12', 1, 780000),
('RT-DC1', 'NX-OS 9.3', 1, 950000),
('RT-RO1', 'EdgeOS 2.0', 1, 320000),
('RT-RO2', 'RouterOS 7.6', 0, 0);

-- Insert switches
INSERT INTO Switches (switch_id, stp_enabled, frames_sent, port_count)
VALUES
('SW-001', 1, 45000000, 48),
('SW-101', 1, 38000000, 48),
('SW-102', 1, 12000000, 24),
('SW-103', 1, 11500000, 24),
('SW-201', 1, 36000000, 48),
('SW-202', 1, 12500000, 24),
('SW-203', 1, 12500000, 24),
('SW-DC1', 1, 28000000, 48),
('SW-DC2', 1, 25000000, 48),
('SW-RO1', 1, 8000000, 48),
('SW-RO2', 0, 0, 24);

-- Insert firewalls
INSERT INTO Firewalls (firewall_id, ids_enabled, blocks)
VALUES
('FW-001', 1, 12500),
('FW-002', 1, 11800),
('FW-101', 1, 8500),
('FW-201', 1, 7800),
('FW-DC1', 1, 9500),
('IDS-DC1', 1, 4200),
('FW-RO1', 1, 3500);

-- Insert router routes
INSERT INTO RouterRoutes (router_id, network, gateway)
VALUES
('RT-001', '10.0.0.0/16', '192.168.1.1'),
('RT-001', '10.1.0.0/16', '192.168.1.2'),
('RT-001', '10.2.0.0/16', '192.168.1.3'),
('RT-002', '10.3.0.0/16', '192.168.2.1'),
('RT-002', '10.4.0.0/16', '192.168.2.2'),
('RT-101', '10.10.0.0/16', '192.168.10.1'),
('RT-101', '10.11.0.0/16', '192.168.10.2'),
('RT-201', '10.20.0.0/16', '192.168.20.1'),
('RT-201', '10.21.0.0/16', '192.168.20.2'),
('RT-DC1', '10.100.0.0/16', '192.168.100.1'),
('RT-DC1', '10.101.0.0/16', '192.168.100.2'),
('RT-DC1', '10.102.0.0/16', '192.168.100.3'),
('RT-RO1', '10.200.0.0/16', '192.168.200.1'),
('RT-RO1', '10.201.0.0/16', '192.168.200.2'),
('RT-RO2', '10.250.0.0/16', '192.168.250.1'),
('RT-001', '172.16.0.0/12', '192.168.1.254'),
('RT-002', '172.17.0.0/12', '192.168.2.254'),
('RT-101', '172.18.0.0/12', '192.168.10.254'),
('RT-201', '172.19.0.0/12', '192.168.20.254'),
('RT-DC1', '172.20.0.0/12', '192.168.100.254'),
('RT-001', '192.168.0.0/16', '192.168.1.253'),
('RT-002', '192.168.0.0/16', '192.168.2.253'),
('RT-101', '192.168.10.0/24', '192.168.10.253'),
('RT-201', '192.168.20.0/24', '192.168.20.253'),
('RT-DC1', '192.168.100.0/24', '192.168.100.253');

-- Insert switch ports with valid device references
INSERT INTO SwitchPorts (switch_id, port_num, is_active, speed, connected_device)
VALUES
-- Core Switch
('SW-001', 1, 1, 10000, 'RT-001'),
('SW-001', 2, 1, 10000, 'RT-002'),
('SW-001', 3, 1, 1000, 'SW-101'),
('SW-001', 4, 1, 1000, 'SW-201'),
('SW-001', 5, 1, 10000, 'SW-DC1'),

-- Building A
('SW-101', 1, 1, 1000, 'SW-102'),
('SW-101', 2, 1, 1000, 'SW-103'),
('SW-101', 3, 1, 1000, 'FW-101'),
('SW-102', 1, 1, 1000, 'PC-101'),
('SW-102', 2, 1, 1000, 'PC-102'),
('SW-103', 1, 1, 1000, 'PC-103'),
('SW-103', 2, 1, 1000, 'PC-104'),

-- Building B
('SW-201', 1, 1, 1000, 'SW-202'),
('SW-201', 2, 1, 1000, 'SW-203'),
('SW-201', 3, 1, 1000, 'FW-201'),
('SW-202', 1, 1, 1000, 'PC-201'),
('SW-202', 2, 1, 1000, 'PC-202'),
('SW-203', 1, 1, 1000, 'PC-203'),
('SW-203', 2, 1, 1000, 'PC-204'),

-- Data Center
('SW-DC1', 1, 1, 10000, 'SRV-01'),
('SW-DC1', 2, 1, 10000, 'SRV-02'),
('SW-DC2', 1, 1, 10000, 'NAS-01'),
('SW-DC2', 2, 1, 10000, 'NAS-02'),

-- Remote Office
('SW-RO1', 1, 1, 1000, 'RT-RO1'),
('SW-RO1', 2, 1, 1000, 'FW-RO1'),
('SW-RO1', 3, 1, 1000, 'PC-RO1');

-- Insert device links with valid references
INSERT INTO DeviceLinks (device1_id, device2_id, link_type)
VALUES
-- Core Links
('RT-001', 'SW-001', '10G Fiber'),
('RT-002', 'SW-001', '10G Fiber'),
('SW-001', 'SW-101', '1G Fiber'),
('SW-001', 'SW-201', '1G Fiber'),
('SW-001', 'SW-DC1', '10G Fiber'),

-- Building A Links
('SW-101', 'SW-102', '1G Copper'),
('SW-101', 'SW-103', '1G Copper'),
('SW-101', 'FW-101', '1G Fiber'),
('RT-101', 'SW-101', '1G Fiber'),
('FW-101', 'RT-101', '1G Fiber'),

-- Building B Links
('SW-201', 'SW-202', '1G Copper'),
('SW-201', 'SW-203', '1G Copper'),
('SW-201', 'FW-201', '1G Fiber'),
('RT-201', 'SW-201', '1G Fiber'),
('FW-201', 'RT-201', '1G Fiber'),

-- Data Center Links
('SW-DC1', 'SW-DC2', '10G Fiber'),
('RT-DC1', 'SW-DC1', '10G Fiber'),
('FW-DC1', 'RT-DC1', '10G Fiber'),
('IDS-DC1', 'SW-DC1', '1G Fiber'),
('SW-DC1', 'SRV-01', '10G Fiber'),

-- Remote Office Links
('RT-RO1', 'SW-RO1', '1G Copper'),
('FW-RO1', 'RT-RO1', '1G Copper'),
('SW-RO1', 'FW-RO1', '1G Copper'),
('SW-RO1', 'PC-RO1', '1G Copper'),
('RT-RO2', 'SW-RO2', '1G Copper');

-- Insert logs
INSERT INTO Logs (severity, message, device_id)
VALUES
('INFO', 'System startup completed', 'RT-001'),
('INFO', 'New route added: 10.0.0.0/16', 'RT-001'),
('WARN', 'High CPU utilization (85%)', 'SW-001'),
('INFO', '1000 packets forwarded', 'RT-101'),
('ERROR', 'Port 5 link down', 'SW-102'),
('INFO', 'Firewall rule updated', 'FW-001'),
('INFO', 'Blocked 5 intrusion attempts', 'FW-002'),
('WARN', 'STP topology change detected', 'SW-101'),
('INFO', 'Device rebooted', 'RT-201'),
('ERROR', 'Power supply failure', 'SW-201'),
('INFO', 'Firmware update completed', 'FW-101'),
('WARN', 'High temperature alert', 'SW-DC1'),
('INFO', 'New device connected', 'SW-202'),
('ERROR', 'Memory threshold exceeded', 'RT-DC1'),
('INFO', 'Backup completed', 'FW-DC1'),
('WARN', 'Port flooding detected', 'SW-203'),
('INFO', 'VPN tunnel established', 'FW-RO1'),
('ERROR', 'Login failed - brute force attempt', 'IDS-DC1'),
('INFO', 'Configuration saved', 'RT-RO1'),
('WARN', 'Fan speed reduced', 'SW-RO1'),
('INFO', 'Scheduled maintenance started', 'RT-002'),
('ERROR', 'Disk space low', 'SW-DC2'),
('INFO', 'Security policy updated', 'FW-201'),
('WARN', 'Link aggregation degraded', 'SW-001'),
('INFO', 'Nightly backup started', 'RT-101');
-- Insert admin settings
INSERT INTO AdminSettings (admin_pass, config_path)
VALUES ('admin123', 'C:\NetworkConfigs\prod.cfg');