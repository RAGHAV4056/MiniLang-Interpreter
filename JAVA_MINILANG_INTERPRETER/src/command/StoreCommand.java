package command;
import java.util.TreeMap;
import model.Variable;
import validation.Validatable;
import validation.IntegerValidator;
import validation.FloatValidator;
import validation.BooleanValidator;
public class StoreCommand extends Command
	{private String variable;
     private String value;
     public StoreCommand(String v, String val)
     	{variable = v;
         value = val;}
    public void execute(TreeMap<String, Variable> variables)
    	{Variable obj;
         Validatable validator;
         validator = new IntegerValidator();
         if(validator.validate(value))
            {obj = new Variable("int", Integer.parseInt(value));}
         else
         	{validator = new FloatValidator();
             if(validator.validate(value))
                {obj = new Variable("float", Float.parseFloat(value));}
             else
             	{validator = new BooleanValidator();
                 if(validator.validate(value))
                    {obj = new Variable("bool", Boolean.parseBoolean(value));}
                 else
                    {obj = new Variable("string", value);}}}
        variables.put(variable, obj);
        System.out.println("[Stored] " + variable);}}