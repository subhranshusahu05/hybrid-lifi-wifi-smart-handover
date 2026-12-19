using System;
using System.IO.Ports;
using System.Windows.Forms;

namespace LiFi_IR_Controller
{
    public partial class Form1 : Form
    {
        SerialPort sp = new SerialPort();
        string currentMode = "LIFI";

        public Form1()
        {
            InitializeComponent();
            LoadComPorts();
        }

        // ========== COM PORT ==========
        void LoadComPorts()
        {
            cmbPort.Items.Clear();
            foreach (string port in SerialPort.GetPortNames())
                cmbPort.Items.Add(port);
            if (cmbPort.Items.Count > 0)
                cmbPort.SelectedIndex = 0;
        }

        private void btnRefresh_Click(object sender, EventArgs e)
        {
            LoadComPorts();
        }

        // ========== CONNECT ==========
        private void btnConnect_Click(object sender, EventArgs e)
        {
            try
            {
                if (sp.IsOpen)
                {
                    MessageBox.Show("Already connected.");
                    return;
                }

                if (cmbPort.SelectedItem == null)
                {
                    MessageBox.Show("No COM port found. Click Refresh.");
                    return;
                }

                sp.PortName = cmbPort.SelectedItem.ToString();
                sp.BaudRate = 9600;
                sp.NewLine = "\n";

                sp.DataReceived -= Sp_DataReceived; // prevent duplicate
                sp.DataReceived += Sp_DataReceived;

                sp.Open();

                lblStatus.Text = "Connected";
                lblStatus.ForeColor = System.Drawing.Color.Lime;
                lblMode.Text = "Mode: LiFi";  // default mode
                lblMode.ForeColor = System.Drawing.Color.Cyan;
            }
            catch (Exception ex)
            {
                MessageBox.Show("Connection Failed: " + ex.Message);
            }
        }

        // ========== DISCONNECT ==========
        private void btnDisconnect_Click(object sender, EventArgs e)
        {
            try
            {
                if (sp.IsOpen)
                {
                    sp.Close();

                    lblStatus.Text = "Disconnected";
                    lblStatus.ForeColor = System.Drawing.Color.Red;

                    lblLifi.Text = "LiFi:OFF";
                    lblLifi.ForeColor = System.Drawing.Color.White;

                    lblIR.Text = "IR: OFF";
                    lblIR.ForeColor = System.Drawing.Color.White;

                    lblWiFi.Text = "WiFi:OFF";
                    lblWiFi.ForeColor = System.Drawing.Color.White;

                    lblMode.Text = "lblMode";
                    lblMode.ForeColor = System.Drawing.Color.White;
                }
                else
                {
                    MessageBox.Show("Not connected.");
                }
            }
            catch (Exception ex)
            {
                MessageBox.Show("Disconnect error: " + ex.Message);
            }
        }

        // ========== SWITCH TO LIFI ==========
        private void btnLiFi_Click(object sender, EventArgs e)
        {
            if (!sp.IsOpen) { MessageBox.Show("Connect first."); return; }

            currentMode = "LIFI";
            sp.WriteLine("LIFI_MODE");

            lblMode.Text = "Mode: LiFi";
            lblMode.ForeColor = System.Drawing.Color.Cyan;

            lblLifi.Text = "LiFi: ON";
            lblLifi.ForeColor = System.Drawing.Color.Lime;

            lblIR.Text = "IR: OFF";
            lblIR.ForeColor = System.Drawing.Color.White;

            lblWiFi.Text = "WiFi:OFF";
            lblWiFi.ForeColor = System.Drawing.Color.White;

            AppendLog("Switched to LiFi mode.");
        }

        // ========== SWITCH TO IR ==========
        private void btnIR_Click(object sender, EventArgs e)
        {
            if (!sp.IsOpen) { MessageBox.Show("Connect first."); return; }

            currentMode = "IR";
            sp.WriteLine("IR_MODE");

            lblMode.Text = "Mode: IR";
            lblMode.ForeColor = System.Drawing.Color.OrangeRed;

            lblIR.Text = "IR: ON";
            lblIR.ForeColor = System.Drawing.Color.OrangeRed;

            lblLifi.Text = "LiFi:OFF";
            lblLifi.ForeColor = System.Drawing.Color.White;

            lblWiFi.Text = "WiFi:OFF";
            lblWiFi.ForeColor = System.Drawing.Color.White;

            AppendLog("Switched to IR mode.");
        }

        // ========== SEND ==========
        private void btnSend_Click(object sender, EventArgs e)
        {
            if (!sp.IsOpen) { MessageBox.Show("Connect first."); return; }

            string msg = txtData.Text.Trim();
            if (string.IsNullOrWhiteSpace(msg)) return;

            try
            {
                sp.WriteLine(msg);
                AppendLog("Sent [" + currentMode + "]: " + msg);
                txtData.Clear();
            }
            catch (Exception ex)
            {
                MessageBox.Show("Send error: " + ex.Message);
            }
        }

        // ========== DATA RECEIVED FROM ARDUINO ==========
        private void Sp_DataReceived(object sender, SerialDataReceivedEventArgs e)
        {
            try
            {
                string data = sp.ReadLine().Trim();

                this.Invoke(new MethodInvoker(() =>
                {
                    AppendLog("RX: " + data);

                    if (data.StartsWith("LIFI:"))
                    {
                        lblLifi.Text = "LiFi: " + data.Substring(5);
                        lblLifi.ForeColor = System.Drawing.Color.Lime;
                        lblIR.Text = "IR: --";
                        lblIR.ForeColor = System.Drawing.Color.White;
                    }
                    else if (data.StartsWith("IR:"))
                    {
                        lblIR.Text = "IR: " + data.Substring(3);
                        lblIR.ForeColor = System.Drawing.Color.OrangeRed;
                        lblLifi.Text = "LiFi: --";
                        lblLifi.ForeColor = System.Drawing.Color.White;
                    }
                }));
            }
            catch { /* port closed mid-read */ }
        }

        // ========== LOG ==========
        void AppendLog(string msg)
        {
            txtLog.Text = "[" + DateTime.Now.ToString("HH:mm:ss") + "] " + msg;
        }
    }
}