using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.IO;
using System.IO.Compression;
using System.Linq;
using System.Reflection;
using System.Text.RegularExpressions;
using System.Windows;
using System.Windows.Controls;
using System.Windows.Markup;
using System.Windows.Media;
using Microsoft.Win32;

namespace ZnavSetup
{
    public class Program
    {
        private const string XamlUi = @"
<Window xmlns='http://schemas.microsoft.com/winfx/2006/xaml/presentation'
        xmlns:x='http://schemas.microsoft.com/winfx/2006/xaml'
        Title='Instalador znavPlugins'
        Width='560' Height='560'
        WindowStartupLocation='CenterScreen'
        WindowStyle='None'
        AllowsTransparency='True'
        Background='Transparent'
        ResizeMode='NoResize'
        FontFamily='Segoe UI'>
    <Window.Resources>
        <Style x:Key='IosPrimaryBtn' TargetType='Button'>
            <Setter Property='Background' Value='#0A84FF'/>
            <Setter Property='Foreground' Value='#F7F7FA'/>
            <Setter Property='FontSize' Value='14'/>
            <Setter Property='FontWeight' Value='SemiBold'/>
            <Setter Property='Padding' Value='18,11'/>
            <Setter Property='Cursor' Value='Hand'/>
            <Setter Property='Template'>
                <Setter.Value>
                    <ControlTemplate TargetType='Button'>
                        <Border x:Name='b' Background='{TemplateBinding Background}' CornerRadius='12' Padding='{TemplateBinding Padding}'>
                            <ContentPresenter HorizontalAlignment='Center' VerticalAlignment='Center'/>
                        </Border>
                        <ControlTemplate.Triggers>
                            <Trigger Property='IsMouseOver' Value='True'><Setter TargetName='b' Property='Background' Value='#2997FF'/></Trigger>
                            <Trigger Property='IsPressed' Value='True'><Setter TargetName='b' Property='Background' Value='#0066CC'/></Trigger>
                        </ControlTemplate.Triggers>
                    </ControlTemplate>
                </Setter.Value>
            </Setter>
        </Style>
        <Style x:Key='IosSecondaryBtn' TargetType='Button'>
            <Setter Property='Background' Value='#2C2C34'/>
            <Setter Property='Foreground' Value='#EBEBF5'/>
            <Setter Property='FontSize' Value='13'/>
            <Setter Property='Padding' Value='14,8'/>
            <Setter Property='Cursor' Value='Hand'/>
            <Setter Property='Template'>
                <Setter.Value>
                    <ControlTemplate TargetType='Button'>
                        <Border x:Name='b' Background='{TemplateBinding Background}' BorderBrush='#1FFFFFFF' BorderThickness='1' CornerRadius='10' Padding='{TemplateBinding Padding}'>
                            <ContentPresenter HorizontalAlignment='Center' VerticalAlignment='Center'/>
                        </Border>
                        <ControlTemplate.Triggers>
                            <Trigger Property='IsMouseOver' Value='True'><Setter TargetName='b' Property='Background' Value='#3A3A44'/></Trigger>
                        </ControlTemplate.Triggers>
                    </ControlTemplate>
                </Setter.Value>
            </Setter>
        </Style>
        <Style x:Key='IosDangerBtn' TargetType='Button' BasedOn='{StaticResource IosSecondaryBtn}'>
            <Setter Property='Foreground' Value='#FF453A'/>
        </Style>
    </Window.Resources>

    <Border Background='#F016161A' BorderBrush='#26FFFFFF' BorderThickness='1' CornerRadius='20' Margin='10'>
        <Grid Margin='24,20,24,20'>
            <Grid.RowDefinitions>
                <RowDefinition Height='Auto'/>
                <RowDefinition Height='Auto'/>
                <RowDefinition Height='*'/>
                <RowDefinition Height='Auto'/>
                <RowDefinition Height='Auto'/>
            </Grid.RowDefinitions>

            <Grid x:Name='TitleBar' Grid.Row='0' Background='Transparent' Margin='0,0,0,16'>
                <StackPanel Orientation='Horizontal' VerticalAlignment='Center'>
                    <Border Background='#260A84FF' BorderBrush='#590A84FF' BorderThickness='1' CornerRadius='10' Width='38' Height='38' Margin='0,0,12,0'>
                        <TextBlock Text='Z' Foreground='#0A84FF' FontSize='20' FontWeight='Bold' HorizontalAlignment='Center' VerticalAlignment='Center'/>
                    </Border>
                    <StackPanel VerticalAlignment='Center'>
                        <StackPanel Orientation='Horizontal'>
                            <TextBlock Text='znavPlugins' Foreground='#F7F7FA' FontSize='20' FontWeight='Bold'/>
                            <Border Background='#2630D158' BorderBrush='#6630D158' BorderThickness='1' CornerRadius='9' Padding='8,2' Margin='10,2,0,2' VerticalAlignment='Center'>
                                <TextBlock Text='Instalador Oficial' Foreground='#30D158' FontSize='11' FontWeight='SemiBold'/>
                            </Border>
                        </StackPanel>
                        <TextBlock Text='Instalacao automatica para ETS2 e American Truck Simulator' Foreground='#9EEBEBF5' FontSize='12'/>
                    </StackPanel>
                </StackPanel>
                <Button x:Name='BtnClose' Content='X' Width='30' Height='30' HorizontalAlignment='Right' VerticalAlignment='Top' Style='{StaticResource IosSecondaryBtn}' Padding='0'/>
            </Grid>

            <Border Grid.Row='1' Background='#D624242A' BorderBrush='#1AFFFFFF' BorderThickness='1' CornerRadius='14' Padding='16' Margin='0,0,0,14'>
                <StackPanel>
                    <TextBlock Text='PASTA DO JOGO' Foreground='#9EEBEBF5' FontSize='11' FontWeight='SemiBold' Margin='0,0,0,10'/>
                    <Grid Margin='0,0,0,10'>
                        <Grid.ColumnDefinitions>
                            <ColumnDefinition Width='Auto'/>
                            <ColumnDefinition Width='*'/>
                            <ColumnDefinition Width='Auto'/>
                        </Grid.ColumnDefinitions>
                        <CheckBox x:Name='ChkEts2' Content='ETS2' Foreground='#F7F7FA' FontWeight='SemiBold' VerticalAlignment='Center' Margin='0,0,10,0'/>
                        <TextBox x:Name='TxtEts2Path' Grid.Column='1' Background='#1C1C22' Foreground='#EBEBF5' BorderBrush='#26FFFFFF' BorderThickness='1' Padding='8,6' VerticalContentAlignment='Center' Margin='0,0,8,0'/>
                        <Button x:Name='BtnBrowseEts2' Grid.Column='2' Content='Procurar' Style='{StaticResource IosSecondaryBtn}' Padding='10,6'/>
                    </Grid>
                    <Grid>
                        <Grid.ColumnDefinitions>
                            <ColumnDefinition Width='Auto'/>
                            <ColumnDefinition Width='*'/>
                            <ColumnDefinition Width='Auto'/>
                        </Grid.ColumnDefinitions>
                        <CheckBox x:Name='ChkAts' Content='ATS ' Foreground='#F7F7FA' FontWeight='SemiBold' VerticalAlignment='Center' Margin='0,0,10,0'/>
                        <TextBox x:Name='TxtAtsPath' Grid.Column='1' Background='#1C1C22' Foreground='#EBEBF5' BorderBrush='#26FFFFFF' BorderThickness='1' Padding='8,6' VerticalContentAlignment='Center' Margin='0,0,8,0'/>
                        <Button x:Name='BtnBrowseAts' Grid.Column='2' Content='Procurar' Style='{StaticResource IosSecondaryBtn}' Padding='10,6'/>
                    </Grid>
                </StackPanel>
            </Border>

            <Border Grid.Row='2' Background='#D624242A' BorderBrush='#1AFFFFFF' BorderThickness='1' CornerRadius='14' Padding='16' Margin='0,0,0,14'>
                <StackPanel>
                    <TextBlock Text='PACOTE EMBUTIDO' Foreground='#9EEBEBF5' FontSize='11' FontWeight='SemiBold' Margin='0,0,0,10'/>
                    <TextBlock Text='• znavPlugins Framework (znav-framework.dll + znavAssets)' Foreground='#F7F7FA' FontSize='13' Margin='0,0,0,6'/>
                    <TextBlock x:Name='TxtIncludedPlugins' Text='• Plugins inclusos: verificando...' Foreground='#30D158' FontSize='13' TextWrapping='Wrap'/>
                </StackPanel>
            </Border>

            <StackPanel Grid.Row='3' Margin='0,0,0,14'>
                <TextBlock x:Name='TxtStatus' Text='Pronto para instalar. Feche o jogo antes de continuar.' Foreground='#9EEBEBF5' FontSize='12' Margin='2,0,0,6'/>
                <ProgressBar x:Name='ProgressBar' Height='6' Minimum='0' Maximum='100' Value='0' Background='#2C2C34' Foreground='#0A84FF' BorderThickness='0'/>
            </StackPanel>

            <Grid Grid.Row='4'>
                <Grid.ColumnDefinitions>
                    <ColumnDefinition Width='Auto'/>
                    <ColumnDefinition Width='*'/>
                    <ColumnDefinition Width='Auto'/>
                </Grid.ColumnDefinitions>
                <Button x:Name='BtnUninstall' Grid.Column='0' Content='Desinstalar' Style='{StaticResource IosDangerBtn}'/>
                <Button x:Name='BtnInstall' Grid.Column='2' Content='Instalar Agora' Style='{StaticResource IosPrimaryBtn}' MinWidth='170'/>
            </Grid>
        </Grid>
    </Border>
</Window>";

        [STAThread]
        public static void Main()
        {
            var app = new Application();
            var win = (Window)XamlReader.Parse(XamlUi);

            var titleBar = (Grid)win.FindName("TitleBar");
            var btnClose = (Button)win.FindName("BtnClose");
            var chkEts2 = (CheckBox)win.FindName("ChkEts2");
            var txtEts2 = (TextBox)win.FindName("TxtEts2Path");
            var btnBrowseEts2 = (Button)win.FindName("BtnBrowseEts2");
            var chkAts = (CheckBox)win.FindName("ChkAts");
            var txtAts = (TextBox)win.FindName("TxtAtsPath");
            var btnBrowseAts = (Button)win.FindName("BtnBrowseAts");
            var txtIncluded = (TextBlock)win.FindName("TxtIncludedPlugins");
            var txtStatus = (TextBlock)win.FindName("TxtStatus");
            var progress = (ProgressBar)win.FindName("ProgressBar");
            var btnInstall = (Button)win.FindName("BtnInstall");
            var btnUninstall = (Button)win.FindName("BtnUninstall");

            string ets2 = FindSteamGame("Euro Truck Simulator 2");
            string ats = FindSteamGame("American Truck Simulator");
            txtEts2.Text = ets2;
            chkEts2.IsChecked = !string.IsNullOrEmpty(ets2);
            txtAts.Text = ats;
            chkAts.IsChecked = !string.IsNullOrEmpty(ats);

            var bundledPlugins = ListBundledPlugins();
            txtIncluded.Text = bundledPlugins.Count > 0
                ? "• Plugins inclusos: " + string.Join(", ", bundledPlugins)
                : "• Somente Framework (adicione plugins em payload/znavPlugins antes de gerar o .exe)";

            titleBar.MouseLeftButtonDown += (s, e) => win.DragMove();
            btnClose.Click += (s, e) => win.Close();

            btnBrowseEts2.Click += (s, e) =>
            {
                string picked = BrowseFolder(txtEts2.Text);
                if (!string.IsNullOrEmpty(picked)) { txtEts2.Text = picked; chkEts2.IsChecked = true; }
            };
            btnBrowseAts.Click += (s, e) =>
            {
                string picked = BrowseFolder(txtAts.Text);
                if (!string.IsNullOrEmpty(picked)) { txtAts.Text = picked; chkAts.IsChecked = true; }
            };

            btnInstall.Click += (s, e) =>
            {
                if (IsGameRunning())
                {
                    MessageBox.Show("Feche o ETS2 / ATS antes de instalar!", "Jogo aberto", MessageBoxButton.OK, MessageBoxImage.Warning);
                    return;
                }

                var targets = new List<string>();
                if (chkEts2.IsChecked == true && !string.IsNullOrWhiteSpace(txtEts2.Text)) targets.Add(txtEts2.Text.Trim());
                if (chkAts.IsChecked == true && !string.IsNullOrWhiteSpace(txtAts.Text)) targets.Add(txtAts.Text.Trim());

                if (targets.Count == 0)
                {
                    MessageBox.Show("Selecione pelo menos um jogo com uma pasta valida.", "Aviso", MessageBoxButton.OK, MessageBoxImage.Warning);
                    return;
                }

                try
                {
                    progress.Value = 25;
                    txtStatus.Text = "Extraindo znavPlugins para a pasta do jogo...";

                    foreach (var gameRoot in targets)
                    {
                        string win64 = Path.Combine(gameRoot, "bin", "win_x64");
                        if (!Directory.Exists(win64))
                            throw new DirectoryNotFoundException("Nao encontrei 'bin\\win_x64' em: " + gameRoot);

                        string pluginsDir = Path.Combine(win64, "plugins");
                        Directory.CreateDirectory(pluginsDir);

                        // Remove legacy SPF DLL if present to avoid conflicts
                        string oldSpf = Path.Combine(pluginsDir, "spf-framework.dll");
                        if (File.Exists(oldSpf)) File.Delete(oldSpf);

                        ExtractEmbeddedPayload(pluginsDir);
                    }

                    progress.Value = 100;
                    txtStatus.Text = "Instalacao concluida! Abra o jogo e aperte DELETE.";
                    MessageBox.Show("znavPlugins instalado com sucesso!\n\nAbra o jogo, clique em OK no aviso de SDK e aperte DELETE para abrir o menu.", "Instalado", MessageBoxButton.OK, MessageBoxImage.Information);
                }
                catch (Exception ex)
                {
                    progress.Value = 0;
                    txtStatus.Text = "Erro: " + ex.Message;
                    MessageBox.Show("Erro durante a instalacao:\n" + ex.Message, "Erro", MessageBoxButton.OK, MessageBoxImage.Error);
                }
            };

            btnUninstall.Click += (s, e) =>
            {
                if (IsGameRunning())
                {
                    MessageBox.Show("Feche o ETS2 / ATS antes de desinstalar!", "Jogo aberto", MessageBoxButton.OK, MessageBoxImage.Warning);
                    return;
                }

                var targets = new List<string>();
                if (chkEts2.IsChecked == true && !string.IsNullOrWhiteSpace(txtEts2.Text)) targets.Add(txtEts2.Text.Trim());
                if (chkAts.IsChecked == true && !string.IsNullOrWhiteSpace(txtAts.Text)) targets.Add(txtAts.Text.Trim());

                if (targets.Count == 0) return;
                if (MessageBox.Show("Deseja remover o znavPlugins das pastas selecionadas?", "Desinstalar", MessageBoxButton.YesNo, MessageBoxImage.Question) != MessageBoxResult.Yes)
                    return;

                foreach (var gameRoot in targets)
                {
                    string pluginsDir = Path.Combine(gameRoot, "bin", "win_x64", "plugins");
                    if (!Directory.Exists(pluginsDir)) continue;

                    string dll = Path.Combine(pluginsDir, "znav-framework.dll");
                    if (File.Exists(dll)) File.Delete(dll);

                    string assets = Path.Combine(pluginsDir, "znavAssets");
                    if (Directory.Exists(assets)) Directory.Delete(assets, true);

                    string plugs = Path.Combine(pluginsDir, "znavPlugins");
                    if (Directory.Exists(plugs)) Directory.Delete(plugs, true);
                }

                progress.Value = 0;
                txtStatus.Text = "znavPlugins removido com sucesso.";
                MessageBox.Show("znavPlugins removido com sucesso!", "Desinstalado", MessageBoxButton.OK, MessageBoxImage.Information);
            };

            app.Run(win);
        }

        private static bool IsGameRunning()
        {
            return Process.GetProcessesByName("eurotrucks2").Length > 0 ||
                   Process.GetProcessesByName("amtrucks").Length > 0;
        }

        private static string BrowseFolder(string current)
        {
            using (var dlg = new System.Windows.Forms.FolderBrowserDialog())
            {
                dlg.Description = "Selecione a pasta raiz do jogo (onde existe bin\\win_x64)";
                if (!string.IsNullOrEmpty(current) && Directory.Exists(current)) dlg.SelectedPath = current;
                return dlg.ShowDialog() == System.Windows.Forms.DialogResult.OK ? dlg.SelectedPath : null;
            }
        }

        private static string FindSteamGame(string folderName)
        {
            var candidates = new List<string>();
            try
            {
                using (var key = Registry.CurrentUser.OpenSubKey(@"Software\Valve\Steam"))
                {
                    var steamPath = key != null ? key.GetValue("SteamPath") as string : null;
                    if (!string.IsNullOrEmpty(steamPath))
                    {
                        steamPath = steamPath.Replace('/', '\\');
                        candidates.Add(Path.Combine(steamPath, "steamapps", "common", folderName));

                        string vdf = Path.Combine(steamPath, "steamapps", "libraryfolders.vdf");
                        if (File.Exists(vdf))
                        {
                            string content = File.ReadAllText(vdf);
                            foreach (Match m in Regex.Matches(content, "\"path\"\\s+\"([^\"]+)\""))
                            {
                                string lib = m.Groups[1].Value.Replace("\\\\", "\\");
                                candidates.Add(Path.Combine(lib, "steamapps", "common", folderName));
                            }
                        }
                    }
                }
            }
            catch { }

            foreach (var drive in new[] { "C:", "D:", "E:", "F:", "G:" })
            {
                candidates.Add(drive + @"\Program Files (x86)\Steam\steamapps\common\" + folderName);
                candidates.Add(drive + @"\SteamLibrary\steamapps\common\" + folderName);
                candidates.Add(drive + @"\Steam\steamapps\common\" + folderName);
            }

            foreach (var p in candidates.Distinct(StringComparer.OrdinalIgnoreCase))
            {
                if (Directory.Exists(Path.Combine(p, "bin", "win_x64"))) return p;
            }
            return "";
        }

        private static List<string> ListBundledPlugins()
        {
            var names = new HashSet<string>(StringComparer.OrdinalIgnoreCase);
            using (var stream = Assembly.GetExecutingAssembly().GetManifestResourceStream("payload.zip"))
            {
                if (stream == null) return new List<string>();
                using (var zip = new ZipArchive(stream, ZipArchiveMode.Read))
                {
                    foreach (var entry in zip.Entries)
                    {
                        var norm = entry.FullName.Replace('\\', '/');
                        if (norm.StartsWith("znavPlugins/", StringComparison.OrdinalIgnoreCase))
                        {
                            var parts = norm.Split(new[] { '/' }, StringSplitOptions.RemoveEmptyEntries);
                            if (parts.Length >= 2) names.Add(parts[1]);
                        }
                    }
                }
            }
            return names.ToList();
        }

        private static void ExtractEmbeddedPayload(string destDir)
        {
            using (var stream = Assembly.GetExecutingAssembly().GetManifestResourceStream("payload.zip"))
            {
                if (stream == null) throw new InvalidOperationException("Recurso payload.zip nao encontrado no instalador.");
                using (var zip = new ZipArchive(stream, ZipArchiveMode.Read))
                {
                    foreach (var entry in zip.Entries)
                    {
                        string fullDest = Path.Combine(destDir, entry.FullName.Replace('/', '\\'));
                        if (string.IsNullOrEmpty(entry.Name))
                        {
                            Directory.CreateDirectory(fullDest);
                        }
                        else
                        {
                            Directory.CreateDirectory(Path.GetDirectoryName(fullDest));
                            entry.ExtractToFile(fullDest, true);
                        }
                    }
                }
            }
        }
    }
}
