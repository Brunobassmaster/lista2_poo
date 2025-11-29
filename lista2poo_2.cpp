


//Catálogo Multimídia com Polimorfismo (Músicas, Vídeos, Podcasts)

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <algorithm>
#include <sstream>
#include <iomanip>

using namespace std;

static string toLower(const string& s)
{
    string r = s;
    transform(r.begin(), r.end(), r.begin(), [](unsigned char c){ return tolower(c); });
    return r;
}

class Midia
{
protected:
    string titulo;
    int ano;
    double duracao; // em minutos

public:
    Midia(const string& t, int a, double d) : titulo(t), ano(a), duracao(d)
    {
        cout << "Midia('" << titulo << "') criada\n";
    }

    virtual ~Midia()
    {
        cout << "Midia('" << titulo << "') destruida\n";
    }

    const string& getTitulo() const { return titulo; }
    int getAno() const { return ano; }
    double getDuracao() const { return duracao; }

    virtual void abrir()
    {
        cout << "Abrindo: " << titulo << "\n";
        reproduzir();
    }

    virtual void reproduzir() = 0;
    virtual string infoDetalhada() const = 0;
    virtual bool combina(const string& filtro) const = 0;
};

class Musica : public Midia
{
    string artista;
    int bitrate;

public:
    Musica(const string& t, int a, double d, const string& art, int br)
      : Midia(t, a, d), artista(art), bitrate(br)
    {
        cout << "Musica('" << titulo << "') criada\n";
    }

    ~Musica() override
    {
        cout << "Musica('" << titulo << "') destruida\n";
    }

    void reproduzir() override
    {
        cout << "Reproduzindo musica: " << titulo << " - " << artista << " (" << duracao << " min)\n";
    }

    string infoDetalhada() const override
    {
        ostringstream out;
        out << fixed << setprecision(2);
        out << "Musica: " << titulo << "\n";
        out << "Artista: " << artista << "\n";
        out << "Ano: " << ano << " Duracao: " << duracao << " min\n";
        out << "Bitrate: " << bitrate << " kbps\n";
        return out.str();
    }

    bool combina(const string& filtro) const override
    {
        string f = toLower(filtro);
        if (toLower(titulo).find(f) != string::npos) return true;
        if (toLower(artista).find(f) != string::npos) return true;
        ostringstream tmp; tmp << bitrate;
        if (tmp.str().find(f) != string::npos) return true;
        return false;
    }
};

class Video : public Midia
{
    string resolucao;
    string codec;

public:
    Video(const string& t, int a, double d, const string& res, const string& c)
      : Midia(t, a, d), resolucao(res), codec(c)
    {
        cout << "Video('" << titulo << "') criado\n";
    }

    ~Video() override
    {
        cout << "Video('" << titulo << "') destruido\n";
    }

    void reproduzir() override
    {
        cout << "Reproduzindo video: " << titulo << " [" << resolucao << "] (" << duracao << " min)\n";
    }

    string infoDetalhada() const override
    {
        ostringstream out;
        out << fixed << setprecision(2);
        out << "Video: " << titulo << "\n";
        out << "Resolucao: " << resolucao << " Codec: " << codec << "\n";
        out << "Ano: " << ano << " Duracao: " << duracao << " min\n";
        return out.str();
    }

    bool combina(const string& filtro) const override
    {
        string f = toLower(filtro);
        if (toLower(titulo).find(f) != string::npos) return true;
        if (toLower(resolucao).find(f) != string::npos) return true;
        if (toLower(codec).find(f) != string::npos) return true;
        return false;
    }
};

class Podcast : public Midia
{
    string host;
    vector<string> convidados;

public:
    Podcast(const string& t, int a, double d, const string& h, const vector<string>& cgs)
      : Midia(t, a, d), host(h), convidados(cgs)
    {
        cout << "Podcast('" << titulo << "') criado\n";
    }

    ~Podcast() override
    {
        cout << "Podcast('" << titulo << "') destruido\n";
    }

    void reproduzir() override
    {
        cout << "Reproduzindo podcast: " << titulo << " - host: " << host << " (" << duracao << " min)\n";
    }

    string infoDetalhada() const override
    {
        ostringstream out;
        out << fixed << setprecision(2);
        out << "Podcast: " << titulo << "\n";
        out << "Host: " << host << "\n";
        out << "Convidados: ";
        for (size_t i = 0; i < convidados.size(); ++i)
        {
            out << convidados[i];
            if (i + 1 < convidados.size()) out << ", ";
        }
        out << "\n";
        out << "Ano: " << ano << " Duracao: " << duracao << " min\n";
        return out.str();
    }

    bool combina(const string& filtro) const override
    {
        string f = toLower(filtro);
        if (toLower(titulo).find(f) != string::npos) return true;
        if (toLower(host).find(f) != string::npos) return true;
        for (const auto& c : convidados)
            if (toLower(c).find(f) != string::npos) return true;
        return false;
    }
};

class Catalogo
{
    vector<unique_ptr<Midia>> itens;

public:
    Catalogo() { cout << "Catalogo criado\n"; }
    ~Catalogo() { cout << "Catalogo destruido\n"; }

    void adicionar(unique_ptr<Midia> m)
    {
        itens.push_back(move(m));
    }

    void listar() const
    {
        cout << "Lista de midias:\n";
        for (const auto& it : itens) cout << " - " << it->getTitulo() << "\n";
    }

    void abrirPorTitulo(const string& titulo)
    {
        for (const auto& it : itens)
        {
            if (toLower(it->getTitulo()) == toLower(titulo))
            {
                it->abrir();
                return;
            }
        }
        cout << "Titulo nao encontrado: " << titulo << "\n";
    }

    void filtrarEListar(const string& filtro) const
    {
        cout << "Resultados para filtro: '" << filtro << "'\n";
        for (const auto& it : itens)
        {
            if (it->combina(filtro))
            {
                cout << it->infoDetalhada() << "\n";
            }
        }
    }

    void abrirTodos()
    {
        for (const auto& it : itens) it->abrir();
    }
};

int main()
{
    Catalogo cat;

    cat.adicionar(make_unique<Musica>("Dia de Sol", 2020, 3.5, "Banda Sol", 320));
    cat.adicionar(make_unique<Video>("Documentario Mar", 2018, 52.0, "1920x1080", "H.264"));
    cat.adicionar(make_unique<Podcast>("TechCast #12", 2024, 78.0, "Joao Pereira", vector<string>{"Ana", "Roberto"}));
    cat.adicionar(make_unique<Musica>("Noite Fria", 2019, 4.2, "Cantora Lua", 256));
    cat.adicionar(make_unique<Video>("Curta Animado", 2021, 12.0, "1280x720", "VP9"));

    cat.listar();
    cout << "\n";
    cat.abrirPorTitulo("Noite Fria");
    cout << "\n";
    cat.filtrarEListar("joao");
    cout << "\n";
    cat.filtrarEListar("1920x1080");
    cout << "\n";
    cat.abrirTodos();

    return 0;
}
