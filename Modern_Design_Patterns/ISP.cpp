#include <vector>
struct Document;

//인터페이스는 클라이언트가 사용하지 않는 메소드를 강제해서는 안된다.
//사용할 메소드만 객체가 가지고 있도록 해야 한다.
//struct IMachine (프린터가 수행하는 기능, 팩스가 수행하는 기능, 스캔기가 수행하는 메소드 모두를 다 가지고 있음) -> 상속 시 필요에 상관없이 세 가지 메소드 모두를 가지게 됨
//{
//  virtual void print(Document& doc) = 0;
//  virtual void fax(Document& doc) = 0;
//  virtual void scan(Document& doc) = 0;
//};
//
//struct MFP : IMachine
//{
//  void print(Document& doc) override;
//  void fax(Document& doc) override;
//  void scan(Document& doc) override;
//};

// 1. Recompile
// 2. Client does not need this
// 3. Forcing implementors to implement too much

struct IPrinter
{
    virtual void print(Document& doc) = 0;
};

struct IScanner
{
    virtual void scan(Document& doc) = 0;
};

struct Printer : IPrinter
{
    void print(Document& doc) override;
};

struct Scanner : IScanner
{
    void scan(Document& doc) override;
};

struct IMachine : IPrinter, IScanner
{
};

struct Machine : IMachine
{
    IPrinter& printer;
    IScanner& scanner;

    Machine(IPrinter& printer, IScanner& scanner)
        : printer{ printer },
        scanner{ scanner }
    {
    }

    void print(Document& doc) override {
        printer.print(doc);
    }
    void scan(Document& doc) override;
};

// IPrinter --> Printer
// everything --> Machine